#include "mpc_plugin.h"
#include "dsp/smoother.h"
#include "dsp/tempo.h"

#include <cmath>

namespace {

constexpr float kMinAttackMs = 5.0f;
constexpr float kMinReleaseMs = 20.0f;
constexpr float kGainSmoothMs = 8.0f;

enum ParamIndex
{
    kGain = 0,
    kDepth,
    kAttack,
    kHold,
    kRelease,
    kDivision,
    kOffset,
    kTimeMode,
    kNumParams
};

float dbToGain(float db)
{
    return std::pow(10.0f, db / 20.0f);
}

int nearestDivision(float normalized)
{
    const int last = mpc::dsp::kNumDivisions - 1;
    return mpc::clamp((int)(normalized * (float)last + 0.5f), 0, last);
}

float msFromNormalized(float normalized, float minMs, float maxMs)
{
    return minMs * std::pow(maxMs / minMs, normalized);
}

float stageBeats(float normalized, bool tempoMode, float minMs, float maxMs, float bpm)
{
    if (tempoMode) return mpc::dsp::divisionBeats(nearestDivision(normalized));
    const float ms = msFromNormalized(normalized, minMs, maxMs);
    return mpc::dsp::secondsToBeats(ms * 0.001f, bpm);
}

}

class ForceDuKick : public mpc::Plugin
{
public:
    ForceDuKick() : mpc::Plugin(makeInfo())
    {
        addParam(mpc::floatParam("gain", "Gain", -24.0f, 24.0f, 0.0f, "dB", 1));
        addParam(mpc::floatParam("depth", "Depth", 0.0f, 24.0f, 12.0f, "dB", 1));
        addParam(mpc::floatParam("attack", "Attack", 0.0f, 1.0f, 0.25f, "", 3));
        addParam(mpc::floatParam("hold", "Hold", 0.0f, 1000.0f, 0.0f, "ms", 0));
        addParam(mpc::floatParam("release", "Release", 0.0f, 1.0f, 0.625f, "", 3));
        addParam(mpc::choiceParam("division", "Division", mpc::dsp::divisionNames(), mpc::dsp::kDivisionQuarter));
        addParam(mpc::floatParam("offset", "Offset", -500.0f, 500.0f, 0.0f, "ms", 0));
        addParam(mpc::choiceParam("time_mode", "Time Mode", {"Ms", "Tempo"}, 1));

        addProgram("Pump", {0.0f, 12.0f, 0.25f, 0.0f, 0.625f, (float)mpc::dsp::kDivisionQuarter, 0.0f, 1.0f});
        addProgram("Duck", {0.0f, 9.0f, 0.125f, 0.0f, 0.4375f, (float)mpc::dsp::kDivisionQuarter, 0.0f, 1.0f});
        addProgram("Deep", {0.0f, 17.0f, 0.25f, 50.0f, 0.625f, (float)mpc::dsp::kDivisionHalf, 0.0f, 1.0f});
        addProgram("Manual ms", {0.0f, 12.0f, 0.30f, 0.0f, 0.47f, (float)mpc::dsp::kDivisionQuarter, 0.0f, 0.0f});
        gainSmooth_.snap(1.0f);
    }

    void prepare(double sampleRate, int maxBlockSize) override
    {
        (void)maxBlockSize;
        suppressDisplayUpdate_ = true;
        gainSmooth_.setTime(kGainSmoothMs, sampleRate);
        gainSmooth_.snap(dbToGain(get(kGain)));
        reset();
        suppressDisplayUpdate_ = false;
    }

    void reset() override
    {
        master_.snap(dbToGain(get(kGain)));
        depth_.snap(dbToGain(-get(kDepth)));
        if (!suppressDisplayUpdate_) requestDisplayUpdate();
    }

    void process(mpc::ProcessContext& ctx) override
    {
        const int frames = ctx.numFrames;
        if (frames <= 0) return;

        const mpc::Transport& transport = ctx.transport;
        const float bpm = mpc::dsp::safeBpm(transport.bpm);
        const double sampleRate = ctx.sampleRate > 0.0 ? ctx.sampleRate : 44100.0;
        const bool active = transport.valid && transport.playing && transport.ppqValid && transport.tempoValid;
        const bool tempoMode = getInt(kTimeMode) == 1;
        const float period = mpc::dsp::divisionBeats(getInt(kDivision));
        const float minSample = (float)(bpm / 60.0 / sampleRate);
        const float maxShortStage = period * 0.45f;
        const float minAttack = mpc::clamp(mpc::dsp::secondsToBeats(kMinAttackMs * 0.001f, bpm), 0.0f, maxShortStage);
        const float minRelease = mpc::clamp(mpc::dsp::secondsToBeats(kMinReleaseMs * 0.001f, bpm), minSample, maxShortStage);
        const float usable = period - minRelease;

        float attack = mpc::clamp(stageBeats(get(kAttack), tempoMode, kMinAttackMs, 200.0f, bpm), minAttack, usable);
        float hold = mpc::clamp(mpc::dsp::secondsToBeats(get(kHold) * 0.001f, bpm), 0.0f, usable - attack);
        float release = mpc::clamp(stageBeats(get(kRelease), tempoMode, kMinReleaseMs, 2000.0f, bpm), minRelease, period - attack - hold);
        const float offset = mpc::dsp::secondsToBeats(get(kOffset) * 0.001f, bpm);

        float phase = active ? mpc::dsp::ppqPhase(transport.ppqPos + offset, period) : 0.0f;
        const float phaseStep = active ? (float)(bpm / 60.0 / sampleRate / period) : 0.0f;

        master_.setTarget(dbToGain(get(kGain)), frames);
        depth_.setTarget(dbToGain(-get(kDepth)), frames);

        for (int i = 0; i < frames; ++i)
        {
            float amount = 0.0f;
            if (active)
            {
                if (attack > 0.0f && phase < attack)
                {
                    const float x = phase / attack;
                    amount = x * x * (3.0f - 2.0f * x);
                }
                else if (phase < attack + hold)
                {
                    amount = 1.0f;
                }
                else if (phase < attack + hold + release)
                {
                    const float x = (phase - attack - hold) / release;
                    const float y = 1.0f - x;
                    amount = y * y;
                }
            }

            const float master = master_.next();
            const float depth = depth_.next();
            const float targetGain = master * (1.0f + (depth - 1.0f) * amount);
            gainSmooth_.setTarget(targetGain);
            const float gain = gainSmooth_.process();

            const float inL = ctx.inputs != nullptr && ctx.numInputs > 0 && ctx.inputs[0] != nullptr ? ctx.inputs[0][i] : 0.0f;
            const float inR = ctx.inputs != nullptr && ctx.numInputs > 1 && ctx.inputs[1] != nullptr ? ctx.inputs[1][i] : inL;
            if (ctx.outputs != nullptr && ctx.outputs[0] != nullptr) ctx.outputs[0][i] = inL * gain;
            if (ctx.outputs != nullptr && ctx.numOutputs > 1 && ctx.outputs[1] != nullptr) ctx.outputs[1][i] = inR * gain;

            phase += phaseStep;
            if (phase >= 1.0f) phase -= 1.0f;
        }
    }

    bool formatValue(int index, float plainValue, std::string& out) override
    {
        if (index != kAttack && index != kRelease) return false;
        const bool tempoMode = getInt(kTimeMode) == 1;
        if (tempoMode)
        {
            char buffer[64];
            std::snprintf(buffer, sizeof(buffer), "%s (%.3f)", mpc::dsp::divisionName(nearestDivision(plainValue)), plainValue);
            out = buffer;
            return true;
        }
        const float minMs = index == kAttack ? kMinAttackMs : kMinReleaseMs;
        const float maxMs = index == kAttack ? 200.0f : 2000.0f;
        char buffer[32];
        std::snprintf(buffer, sizeof(buffer), "%.1f ms", msFromNormalized(plainValue, minMs, maxMs));
        out = buffer;
        return true;
    }

private:
    static mpc::PluginInfo makeInfo()
    {
        mpc::PluginInfo info;
        info.name = "Force du kick";
        info.vendor = "Adrichou";
        info.uniqueId = MPC_FOURCC(kUid[0], kUid[1], kUid[2], kUid[3]);
        info.version = 1000;
        info.isInstrument = false;
        info.numInputs = 2;
        info.numOutputs = 2;
        info.tailSamples = 1;
        return info;
    }

    static constexpr char kUid[5] = "Ag3E";

    mpc::dsp::LinearRamp master_;
    mpc::dsp::LinearRamp depth_;
    mpc::dsp::Smoother gainSmooth_;
    bool suppressDisplayUpdate_ = false;
};

MPC_PLUGIN_ENTRY(ForceDuKick)
