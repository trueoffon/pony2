#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

// PresetSpec: name, warpOn, warpDepth, pitchOn, pitchAmt, pitchScaleIdx,
//             earFlipOn, earFlipSpd, stereoWidth, stutterOn, stutterChop, stutterGridIdx,
//             reverseOn, reverseAmt, tapeStopAmt, fatOn, fatDrive, filterCutoffHz, organicChaos, dryWetMix
const std::array<PresetSpec, 18> PonyBeatbreakerAudioProcessor::presets = {{
    { u8"01. Cloudsdale Bounce — Лёгкий кач",         true,  0.35f, true,  0.30f, 0, true,  0.35f, 0.55f, false, 0.20f, 1, false, 0.15f, 0.10f, true,  0.35f, 14500.0f, 0.25f, 1.00f },
    { u8"02. Night Half-Time — Замедление ночи",       true,  0.65f, true,  0.25f, 2, false, 0.20f, 0.45f, false, 0.15f, 0, true,  0.20f, 0.45f, true,  0.40f,  5200.0f, 0.30f, 0.92f },
    { u8"03. Stereo Ear-Flip — Переброс по ушам",      false, 0.20f, false, 0.20f, 1, true,  0.55f, 0.85f, true,  0.45f, 1, false, 0.10f, 0.00f, false, 0.25f, 16000.0f, 0.45f, 1.00f },
    { u8"04. Discord Storm — Контролируемый шторм",    true,  0.55f, true,  0.60f, 0, true,  0.65f, 0.80f, true,  0.55f, 2, true,  0.45f, 0.35f, true,  0.65f, 11500.0f, 0.68f, 0.95f },
    { u8"05. Fat Pony Smash — Плотный жир",            false, 0.25f, true,  0.35f, 3, false, 0.20f, 0.50f, true,  0.35f, 0, false, 0.00f, 0.25f, true,  0.75f,  7800.0f, 0.40f, 1.00f },
    { u8"06. Twilight Flow — Мягкий грув",             true,  0.25f, true,  0.25f, 1, true,  0.25f, 0.60f, false, 0.15f, 1, true,  0.25f, 0.15f, true,  0.35f,  9500.0f, 0.20f, 0.88f },
    { u8"07. Pinkie Micro-Roll — Быстрые дроби",       false, 0.20f, true,  0.30f, 1, true,  0.45f, 0.70f, true,  0.65f, 2, true,  0.35f, 0.20f, true,  0.40f, 15000.0f, 0.55f, 1.00f },
    { u8"08. Celestia Velvet — Бархатный полутемп",    true,  0.50f, true,  0.20f, 2, false, 0.15f, 0.65f, false, 0.10f, 0, true,  0.30f, 0.30f, true,  0.35f,  4200.0f, 0.30f, 0.85f },
    { u8"09. Nightmare Edge — Тёмный напор",           true,  0.55f, true,  0.55f, 0, true,  0.60f, 0.75f, true,  0.55f, 1, true,  0.40f, 0.50f, true,  0.60f,  6400.0f, 0.70f, 1.00f },
    { u8"10. Rainbow Dash — Скоростной срыв",          true,  0.45f, true,  0.50f, 1, true,  0.70f, 0.90f, true,  0.50f, 2, true,  0.50f, 0.40f, true,  0.45f, 17500.0f, 0.62f, 1.00f },
    { u8"11. Applejack Punch — Сухой ударный грув",    false, 0.15f, false, 0.15f, 3, false, 0.15f, 0.40f, true,  0.30f, 0, false, 0.00f, 0.20f, true,  0.80f, 10500.0f, 0.22f, 0.90f },
    { u8"12. Rarity Crystal — Широкое стерео",         false, 0.20f, true,  0.40f, 2, true,  0.60f, 0.95f, false, 0.15f, 1, true,  0.35f, 0.10f, true,  0.30f, 18000.0f, 0.38f, 0.92f },
    { u8"13. Fluttershy Whisper — Деликатный воздух",  true,  0.20f, true,  0.18f, 1, true,  0.22f, 0.55f, false, 0.10f, 1, true,  0.20f, 0.05f, true,  0.15f,  6800.0f, 0.14f, 0.75f },
    { u8"14. Crystal Empire — Кристальные ступени",    true,  0.30f, true,  0.70f, 2, true,  0.45f, 0.80f, false, 0.20f, 1, true,  0.40f, 0.15f, true,  0.40f, 16500.0f, 0.50f, 0.95f },
    { u8"15. Shadowbolts Glitch — Рваный глитч",       true,  0.40f, true,  0.45f, 0, true,  0.50f, 0.75f, true,  0.72f, 2, true,  0.60f, 0.55f, true,  0.55f,  8900.0f, 0.66f, 1.00f },
    { u8"16. Vinyl Scratch — Клубный брейкбит",        true,  0.50f, true,  0.40f, 3, true,  0.55f, 0.85f, true,  0.60f, 1, true,  0.55f, 0.65f, true,  0.70f, 13200.0f, 0.64f, 1.00f },
    { u8"17. Octavia Chamber — Глубокая лента",        true,  0.72f, true,  0.22f, 0, false, 0.15f, 0.45f, false, 0.10f, 0, true,  0.25f, 0.60f, true,  0.48f,  3400.0f, 0.28f, 0.88f },
    { u8"18. Chaos Overdrive — Максимум драйва",       true,  0.60f, true,  0.65f, 0, true,  0.68f, 0.92f, true,  0.62f, 2, true,  0.65f, 0.60f, true,  0.82f, 12500.0f, 0.70f, 1.00f }
}};

PonyBeatbreakerAudioProcessor::PonyBeatbreakerAudioProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), true)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMS", createParameterLayout())
{
    for (auto& s : scopeSamples)
        s.store(0.0f);
    for (auto& f : stepActivityFlags)
        f.store(0);
}

juce::AudioProcessorValueTreeState::ParameterLayout PonyBeatbreakerAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterBool>("pure_beat", "PURE BEAT", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("organic_chaos",
        juce::String(juce::CharPointer_UTF8(u8"Органика <-> Хаос")),
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));

    params.push_back(std::make_unique<juce::AudioParameterBool>("warp_on", "TEMPO WARP ON", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("warp_depth", "Warp Depth",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.40f));

    params.push_back(std::make_unique<juce::AudioParameterBool>("pitch_on", "CHAOS PITCH ON", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("pitch_amt", "Pitch Steps",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("pitch_scale", "Pitch Scale",
        juce::StringArray {
            juce::String(juce::CharPointer_UTF8(u8"Минор")),
            juce::String(juce::CharPointer_UTF8(u8"Пентатоника")),
            juce::String(juce::CharPointer_UTF8(u8"Октавы")),
            juce::String(juce::CharPointer_UTF8(u8"Квинты"))
        }, 0));

    params.push_back(std::make_unique<juce::AudioParameterBool>("earflip_on", "EAR FLIP ON", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("earflip_spd", "Ear Flip Speed",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.40f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("stereo_width", "Stereo Width",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.55f));

    params.push_back(std::make_unique<juce::AudioParameterBool>("stutter_on", "STUTTER & GATE ON", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("stutter_chop", "Stutter Chop",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.45f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("stutter_grid", "Stutter Grid",
        juce::StringArray { "1/8", "1/16", "1/32" }, 1));

    params.push_back(std::make_unique<juce::AudioParameterBool>("reverse_on", "REVERSE & STOP ON", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("reverse_amt", "Reverse Prob",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tapestop_amt", "Tape Stop",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));

    params.push_back(std::make_unique<juce::AudioParameterBool>("fat_on", "SATURATION & FILTER ON", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("fat_drive", "Fat Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.40f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filter_cutoff", "Filter Cutoff Hz",
        juce::NormalisableRange<float>(400.0f, 18000.0f, 1.0f, 0.35f), 14500.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("dry_wet", "Dry/Wet Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 1.00f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("out_gain", "Output Gain dB",
        juce::NormalisableRange<float>(-12.0f, 6.0f, 0.1f), 0.0f));

    return { params.begin(), params.end() };
}

void PonyBeatbreakerAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    sampleCounter = 0;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(juce::jmax(1, samplesPerBlock));
    spec.numChannels = 2;

    lowpass120.prepare(spec);
    lowpass120.setType(juce::dsp::LinkwitzRileyFilterType::lowpass);
    lowpass120.setCutoffFrequency(120.0f);

    highpass120.prepare(spec);
    highpass120.setType(juce::dsp::LinkwitzRileyFilterType::highpass);
    highpass120.setCutoffFrequency(120.0f);

    toneFilter.prepare(spec);
    toneFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    toneFilter.setResonance(0.95f);
    toneFilter.setCutoffFrequency(14500.0f);
    lastFilterCutoff = 14500.0f;

    const int maxDelaySamples = static_cast<int>(currentSampleRate * 2.5) + 32;
    delayBufferL.assign(static_cast<size_t>(maxDelaySamples), 0.0f);
    delayBufferR.assign(static_cast<size_t>(maxDelaySamples), 0.0f);
    writePos = 0;
    loopReadPos = 0;
    loopLengthSamples = juce::jmax(64, static_cast<int>(currentSampleRate * 0.0625));

    const double smoothTime = 0.015;
    pureBeatSmooth.reset(currentSampleRate, smoothTime);
    warpSmooth.reset(currentSampleRate, smoothTime);
    pitchSmooth.reset(currentSampleRate, smoothTime);
    earFlipSmooth.reset(currentSampleRate, smoothTime);
    widthSmooth.reset(currentSampleRate, smoothTime);
    stutterSmooth.reset(currentSampleRate, smoothTime);
    reverseSmooth.reset(currentSampleRate, smoothTime);
    tapeStopSmooth.reset(currentSampleRate, smoothTime);
    fatSmooth.reset(currentSampleRate, smoothTime);
    cutoffSmooth.reset(currentSampleRate, smoothTime);
    chaosSmooth.reset(currentSampleRate, smoothTime);
    dryWetSmooth.reset(currentSampleRate, smoothTime);
    outGainSmooth.reset(currentSampleRate, smoothTime);

    resetTransientState();
}

void PonyBeatbreakerAudioProcessor::releaseResources()
{
    std::fill(delayBufferL.begin(), delayBufferL.end(), 0.0f);
    std::fill(delayBufferR.begin(), delayBufferR.end(), 0.0f);
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PonyBeatbreakerAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}
#endif

float PonyBeatbreakerAudioProcessor::nextRandomUnit() noexcept
{
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return static_cast<float>(rngState) / static_cast<float>(0xFFFFFFFFu);
}

void PonyBeatbreakerAudioProcessor::resetTransientState()
{
    writePos = 0;
    loopReadPos = 0;
    isReversing = false;
    reverseReadPos = 0;
    isTapeStopping = false;
    tapeStopPos = 0.0f;
    tapeStopSpeed = 1.0f;
    panPhase = 0.0f;
    pitchRatioCurrent = 1.0f;
    pitchRatioTarget = 1.0f;
    std::fill(delayBufferL.begin(), delayBufferL.end(), 0.0f);
    std::fill(delayBufferR.begin(), delayBufferR.end(), 0.0f);
    lowpass120.reset();
    highpass120.reset();
    toneFilter.reset();
}

float PonyBeatbreakerAudioProcessor::softClipSample(float x, float ceiling) const noexcept
{
    if (ceiling <= 0.05f) ceiling = 0.96f;
    const float scaled = x / ceiling;
    if (scaled > 1.0f) return ceiling * (1.0f - std::exp(-(scaled - 1.0f) * 2.0f) * 0.25f);
    if (scaled < -1.0f) return -ceiling * (1.0f - std::exp(-(-scaled - 1.0f) * 2.0f) * 0.25f);
    return ceiling * std::tanh(scaled);
}

void PonyBeatbreakerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, numSamples);

    if (totalNumInputChannels < 2 || totalNumOutputChannels < 2 || numSamples <= 0)
        return;

    const bool pureBeatFlag = apvts.getRawParameterValue("pure_beat")->load() > 0.5f;
    const float chaosRaw = apvts.getRawParameterValue("organic_chaos")->load();

    const bool warpOnFlag = apvts.getRawParameterValue("warp_on")->load() > 0.5f;
    const float warpDepthRaw = apvts.getRawParameterValue("warp_depth")->load();

    const bool pitchOnFlag = apvts.getRawParameterValue("pitch_on")->load() > 0.5f;
    const float pitchAmtRaw = apvts.getRawParameterValue("pitch_amt")->load();
    const int pitchScaleIdx = static_cast<int>(apvts.getRawParameterValue("pitch_scale")->load());

    const bool earFlipOnFlag = apvts.getRawParameterValue("earflip_on")->load() > 0.5f;
    const float earFlipSpdRaw = apvts.getRawParameterValue("earflip_spd")->load();
    const float stereoWidthRaw = apvts.getRawParameterValue("stereo_width")->load();

    const bool stutterOnFlag = apvts.getRawParameterValue("stutter_on")->load() > 0.5f;
    const float stutterChopRaw = apvts.getRawParameterValue("stutter_chop")->load();
    const int stutterGridIdx = static_cast<int>(apvts.getRawParameterValue("stutter_grid")->load());

    const bool reverseOnFlag = apvts.getRawParameterValue("reverse_on")->load() > 0.5f;
    const float reverseAmtRaw = apvts.getRawParameterValue("reverse_amt")->load();
    const float tapeStopRaw = apvts.getRawParameterValue("tapestop_amt")->load();

    const bool fatOnFlag = apvts.getRawParameterValue("fat_on")->load() > 0.5f;
    const float fatDriveRaw = apvts.getRawParameterValue("fat_drive")->load();
    const float cutoffRaw = apvts.getRawParameterValue("filter_cutoff")->load();

    const float dryWetRaw = apvts.getRawParameterValue("dry_wet")->load();
    const float outGainDb = apvts.getRawParameterValue("out_gain")->load();

    float effectiveChaos = chaosRaw;
    if (warpOnFlag && stutterOnFlag && effectiveChaos > 0.70f)
        effectiveChaos = 0.70f;

    pureBeatSmooth.setTargetValue(pureBeatFlag ? 1.0f : 0.0f);
    chaosSmooth.setTargetValue(effectiveChaos);
    warpSmooth.setTargetValue(warpOnFlag ? warpDepthRaw : 0.0f);
    pitchSmooth.setTargetValue(pitchOnFlag ? pitchAmtRaw : 0.0f);
    earFlipSmooth.setTargetValue(earFlipOnFlag ? earFlipSpdRaw : 0.0f);
    widthSmooth.setTargetValue(earFlipOnFlag ? stereoWidthRaw : 0.5f);
    stutterSmooth.setTargetValue(stutterOnFlag ? stutterChopRaw : 0.0f);
    reverseSmooth.setTargetValue(reverseOnFlag ? reverseAmtRaw : 0.0f);
    tapeStopSmooth.setTargetValue(reverseOnFlag ? tapeStopRaw : 0.0f);
    fatSmooth.setTargetValue(fatOnFlag ? fatDriveRaw : 0.0f);
    cutoffSmooth.setTargetValue(fatOnFlag ? cutoffRaw : 18000.0f);
    dryWetSmooth.setTargetValue(dryWetRaw);
    outGainSmooth.setTargetValue(juce::Decibels::decibelsToGain(outGainDb));

    juce::AudioBuffer<float> dryBuffer(2, numSamples);
    dryBuffer.copyFrom(0, 0, buffer, 0, 0, numSamples);
    dryBuffer.copyFrom(1, 0, buffer, 1, 0, numSamples);

    juce::AudioBuffer<float> lowBand(2, numSamples);
    juce::AudioBuffer<float> highBand(2, numSamples);
    lowBand.copyFrom(0, 0, buffer, 0, 0, numSamples);
    lowBand.copyFrom(1, 0, buffer, 1, 0, numSamples);
    highBand.copyFrom(0, 0, buffer, 0, 0, numSamples);
    highBand.copyFrom(1, 0, buffer, 1, 0, numSamples);

    juce::dsp::AudioBlock<float> lowBlock(lowBand);
    juce::dsp::AudioBlock<float> highBlock(highBand);
    lowpass120.process(juce::dsp::ProcessContextReplacing<float>(lowBlock));
    highpass120.process(juce::dsp::ProcessContextReplacing<float>(highBlock));

    double bpm = 120.0;
    if (auto* playHead = getPlayHead())
    {
        if (auto pos = playHead->getPosition())
        {
            if (pos->getBpm().hasValue() && *pos->getBpm() > 20.0)
                bpm = *pos->getBpm();
        }
    }

    const double quarterSamples = (60.0 / bpm) * currentSampleRate;
    const int samplesPer16th = juce::jmax(32, static_cast<int>(quarterSamples / 4.0));
    const int delayCapacity = static_cast<int>(delayBufferL.size());

    int gridSamples = samplesPer16th;
    if (stutterGridIdx == 0)
        gridSamples = juce::jmax(64, static_cast<int>(quarterSamples / 2.0)); // 1/8
    else if (stutterGridIdx == 2)
        gridSamples = juce::jmax(24, static_cast<int>(quarterSamples / 8.0)); // 1/32

    static const float scales[4][5] = {
        { 1.0f, 1.189207f, 1.334840f, 1.498307f, 0.749154f }, // Минор
        { 1.0f, 1.122462f, 1.334840f, 1.498307f, 1.781797f }, // Пентатоника
        { 1.0f, 2.000000f, 0.500000f, 2.000000f, 1.000000f }, // Октавы
        { 1.0f, 1.498307f, 0.749154f, 1.498307f, 2.000000f }  // Квинты
    };

    const int safeScaleIdx = juce::jlimit(0, 3, pitchScaleIdx);

    auto* highL = highBand.getWritePointer(0);
    auto* highR = highBand.getWritePointer(1);
    auto* lowL  = lowBand.getWritePointer(0);
    auto* lowR  = lowBand.getWritePointer(1);

    float peakL = 0.0f;
    float peakR = 0.0f;

    const int scopeDecim = juce::jmax(1, static_cast<int>(currentSampleRate / 2200.0));

    for (int i = 0; i < numSamples; ++i)
    {
        const float bypassMix = pureBeatSmooth.getNextValue();
        const float chaosVal  = chaosSmooth.getNextValue();
        const float warpVal   = warpSmooth.getNextValue();
        const float pitchVal  = pitchSmooth.getNextValue();
        const float earVal    = earFlipSmooth.getNextValue();
        const float widthVal  = widthSmooth.getNextValue();
        const float stutVal   = stutterSmooth.getNextValue();
        const float revVal    = reverseSmooth.getNextValue();
        const float stopVal   = tapeStopSmooth.getNextValue();
        const float fatVal    = fatSmooth.getNextValue();
        const float cutoffVal = cutoffSmooth.getNextValue();
        const float wetMix    = dryWetSmooth.getNextValue();
        const float outGain   = outGainSmooth.getNextValue();

        const int step16 = static_cast<int>((sampleCounter / static_cast<uint64_t>(samplesPer16th)) % 16ULL);
        const bool isStepBoundary = ((sampleCounter % static_cast<uint64_t>(samplesPer16th)) == 0ULL);

        if (isStepBoundary)
        {
            currentStep16.store(step16);
            int flags = 0;

            // 1. Pitch step
            if (pitchVal > 0.01f && nextRandomUnit() < (pitchVal * (0.20f + 0.65f * chaosVal)))
            {
                const int idx = static_cast<int>(nextRandomUnit() * 5.0f) % 5;
                pitchRatioTarget = scales[safeScaleIdx][idx];
                flags |= 1;
            }
            else
            {
                pitchRatioTarget = 1.0f;
            }

            // 2. Stutter loop setup
            loopLengthSamples = juce::jlimit(24, delayCapacity / 2, gridSamples);
            loopReadPos = (writePos - loopLengthSamples + delayCapacity) % delayCapacity;
            if (stutVal > 0.05f && (step16 % 2 == 1))
                flags |= 2;

            // 3. Reverse & Tape Stop triggers (на концах 4-шаговых фраз или по вероятности)
            if (revVal > 0.02f && (step16 % 4 == 3) && nextRandomUnit() < (revVal * (0.35f + 0.65f * chaosVal)))
            {
                isReversing = true;
                reverseLengthSamples = juce::jlimit(128, delayCapacity / 2, samplesPer16th * 2);
                reverseReadPos = (writePos - 1 + delayCapacity) % delayCapacity;
                flags |= 4;
            }
            else
            {
                isReversing = false;
            }

            if (stopVal > 0.02f && (step16 == 7 || step16 == 15) && nextRandomUnit() < (stopVal * (0.40f + 0.60f * chaosVal)))
            {
                isTapeStopping = true;
                tapeStopPos = static_cast<float>(writePos);
                tapeStopSpeed = 1.0f;
                flags |= 8;
            }
            else if (step16 % 4 == 0)
            {
                isTapeStopping = false;
                tapeStopSpeed = 1.0f;
            }

            stepActivityFlags[static_cast<size_t>(step16)].store(flags);
        }

        pitchRatioCurrent += (pitchRatioTarget - pitchRatioCurrent) * 0.0025f;

        delayBufferL[static_cast<size_t>(writePos)] = highL[i];
        delayBufferR[static_cast<size_t>(writePos)] = highR[i];

        float outL = highL[i];
        float outR = highR[i];

        // 1. TEMPO WARP + CHAOS PITCH
        if (warpVal > 0.005f || pitchVal > 0.005f)
        {
            const float warpFactor = 1.0f - warpVal * 0.25f * (0.3f + 0.7f * chaosVal);
            const float effectiveRate = pitchRatioCurrent * warpFactor;
            const int readIdx = (writePos - static_cast<int>(samplesPer16th * 0.5f * effectiveRate) + delayCapacity * 4) % delayCapacity;
            const float wetL = delayBufferL[static_cast<size_t>(readIdx)];
            const float wetR = delayBufferR[static_cast<size_t>(readIdx)];
            const float blend = juce::jlimit(0.0f, 1.0f, (warpVal + pitchVal) * 0.65f);
            outL = outL * (1.0f - blend) + wetL * blend;
            outR = outR * (1.0f - blend) + wetR * blend;
        }

        // 2. REVERSE & TAPE STOP
        if (isReversing && revVal > 0.005f)
        {
            const float revL = delayBufferL[static_cast<size_t>(reverseReadPos)];
            const float revR = delayBufferR[static_cast<size_t>(reverseReadPos)];
            reverseReadPos = (reverseReadPos - 1 + delayCapacity) % delayCapacity;
            outL = outL * (1.0f - revVal * 0.85f) + revL * (revVal * 0.85f);
            outR = outR * (1.0f - revVal * 0.85f) + revR * (revVal * 0.85f);
        }

        if (isTapeStopping && stopVal > 0.005f)
        {
            const int idx0 = static_cast<int>(tapeStopPos) % delayCapacity;
            const float stopL = delayBufferL[static_cast<size_t>((idx0 + delayCapacity) % delayCapacity)] * tapeStopSpeed;
            const float stopR = delayBufferR[static_cast<size_t>((idx0 + delayCapacity) % delayCapacity)] * tapeStopSpeed;
            tapeStopPos += tapeStopSpeed;
            tapeStopSpeed = juce::jmax(0.0f, tapeStopSpeed - (1.0f / static_cast<float>(samplesPer16th * 1.5f)));
            outL = outL * (1.0f - stopVal) + stopL * stopVal;
            outR = outR * (1.0f - stopVal) + stopR * stopVal;
        }

        // 3. STUTTER & GATE
        if (stutVal > 0.005f)
        {
            const int posInLoop = (loopReadPos - (writePos - loopLengthSamples + delayCapacity) + delayCapacity) % delayCapacity;
            const float fadeLen = juce::jmin(28.0f, static_cast<float>(loopLengthSamples) * 0.25f);
            const float edgeFade = juce::jmin(1.0f, juce::jmin(static_cast<float>(posInLoop) / fadeLen,
                                                            static_cast<float>(loopLengthSamples - posInLoop) / fadeLen));
            const float rollL = delayBufferL[static_cast<size_t>(loopReadPos)] * edgeFade;
            const float rollR = delayBufferR[static_cast<size_t>(loopReadPos)] * edgeFade;

            loopReadPos = (loopReadPos + 1) % delayCapacity;
            if (posInLoop >= loopLengthSamples - 1)
                loopReadPos = (writePos - loopLengthSamples + delayCapacity) % delayCapacity;

            const float accentKeep = (step16 % 4 == 0) ? 0.5f : 1.0f;
            const float mixStut = stutVal * (0.35f + 0.55f * chaosVal) * accentKeep;
            outL = outL * (1.0f - mixStut) + rollL * mixStut;
            outR = outR * (1.0f - mixStut) + rollR * mixStut;
        }

        // 4. SATURATION & FILTER
        if (fatOnFlag)
        {
            if (std::abs(cutoffVal - lastFilterCutoff) > 0.5f)
            {
                toneFilter.setCutoffFrequency(juce::jlimit(400.0f, 18000.0f, cutoffVal));
                lastFilterCutoff = cutoffVal;
            }

            if (cutoffVal < 17800.0f)
            {
                outL = toneFilter.processSample(0, outL);
                outR = toneFilter.processSample(1, outR);
            }

            if (fatVal > 0.005f)
            {
                const float drive = 1.0f + fatVal * 3.8f;
                outL = softClipSample(outL * drive, 0.95f);
                outR = softClipSample(outR * drive, 0.95f);
            }
        }

        // 5. EAR FLIP + STEREO WIDTH
        if (earVal > 0.005f || std::abs(widthVal - 0.5f) > 0.01f)
        {
            const float panFreq = 0.5f + earVal * (3.0f + 4.0f * chaosVal);
            panPhase += static_cast<float>(2.0 * juce::MathConstants<double>::pi * panFreq / currentSampleRate);
            if (panPhase > juce::MathConstants<double>::twoPi)
                panPhase -= static_cast<float>(juce::MathConstants<double>::twoPi);

            const float panPos = std::sin(panPhase) * juce::jlimit(0.0f, 0.85f, earVal * (0.4f + 0.6f * chaosVal));
            const float gainL = std::cos((panPos + 1.0f) * 0.25f * juce::MathConstants<float>::pi);
            const float gainR = std::sin((panPos + 1.0f) * 0.25f * juce::MathConstants<float>::pi);

            const float widthFactor = 0.4f + widthVal * 1.4f; // 0.4 .. 1.8
            const float mid = 0.5f * (outL + outR);
            const float side = 0.5f * (outL - outR) * widthFactor;
            outL = mid * gainL * 1.41421356f + side;
            outR = mid * gainR * 1.41421356f - side;
        }

        const float bassCenterL = 0.85f * lowL[i] + 0.15f * lowR[i];
        const float bassCenterR = 0.85f * lowR[i] + 0.15f * lowL[i];

        float processedL = softClipSample((bassCenterL + outL) * outGain, 0.96f);
        float processedR = softClipSample((bassCenterR + outR) * outGain, 0.96f);

        const float dryL = dryBuffer.getSample(0, i);
        const float dryR = dryBuffer.getSample(1, i);

        const float wetBlendedL = dryL * (1.0f - wetMix) + processedL * wetMix;
        const float wetBlendedR = dryR * (1.0f - wetMix) + processedR * wetMix;

        const float finalL = wetBlendedL * (1.0f - bypassMix) + dryL * bypassMix;
        const float finalR = wetBlendedR * (1.0f - bypassMix) + dryR * bypassMix;

        buffer.setSample(0, i, finalL);
        buffer.setSample(1, i, finalR);

        peakL = juce::jmax(peakL, std::abs(finalL));
        peakR = juce::jmax(peakR, std::abs(finalR));

        if ((sampleCounter % static_cast<uint64_t>(scopeDecim)) == 0ULL)
        {
            scopeSamples[static_cast<size_t>(scopeWriteIdx)].store(0.5f * (finalL + finalR));
            scopeWriteIdx = (scopeWriteIdx + 1) % scopeSize;
        }

        writePos = (writePos + 1) % delayCapacity;
        ++sampleCounter;
    }

    outputLevelL.store(juce::jmax(peakL, outputLevelL.load() * 0.82f));
    outputLevelR.store(juce::jmax(peakR, outputLevelR.load() * 0.82f));

    warpActivePulse.store(warpOnFlag && !pureBeatFlag);
    pitchActivePulse.store(pitchOnFlag && !pureBeatFlag);
    earFlipActivePulse.store(earFlipOnFlag && !pureBeatFlag);
    stutterActivePulse.store(stutterOnFlag && !pureBeatFlag);
    reverseActivePulse.store(reverseOnFlag && !pureBeatFlag);
    fatActivePulse.store(fatOnFlag && !pureBeatFlag);
}

void PonyBeatbreakerAudioProcessor::randomizeParameters()
{
    auto setBool = [this](const char* id, bool val) {
        if (auto* p = apvts.getParameter(id))
            p->setValueNotifyingHost(val ? 1.0f : 0.0f);
    };
    auto setFloat = [this](const char* id, float val) {
        if (auto* p = apvts.getParameter(id))
            p->setValueNotifyingHost(p->convertTo0to1(val));
    };
    auto setChoice = [this](const char* id, int idx, int maxIdx) {
        if (auto* p = apvts.getParameter(id))
            p->setValueNotifyingHost(static_cast<float>(idx) / static_cast<float>(maxIdx));
    };

    const bool warpOn = nextRandomUnit() > 0.35f;
    const bool stutOn = nextRandomUnit() > 0.40f;
    float chaos = 0.20f + nextRandomUnit() * 0.65f;
    if (warpOn && stutOn && chaos > 0.70f)
        chaos = 0.70f;

    setBool("pure_beat", false);
    setFloat("organic_chaos", chaos);

    setBool("warp_on", warpOn);
    setFloat("warp_depth", 0.20f + nextRandomUnit() * 0.55f);

    setBool("pitch_on", nextRandomUnit() > 0.30f);
    setFloat("pitch_amt", 0.20f + nextRandomUnit() * 0.55f);
    setChoice("pitch_scale", static_cast<int>(nextRandomUnit() * 4.0f) % 4, 3);

    setBool("earflip_on", nextRandomUnit() > 0.30f);
    setFloat("earflip_spd", 0.20f + nextRandomUnit() * 0.65f);
    setFloat("stereo_width", 0.45f + nextRandomUnit() * 0.50f);

    setBool("stutter_on", stutOn);
    setFloat("stutter_chop", 0.25f + nextRandomUnit() * 0.55f);
    setChoice("stutter_grid", static_cast<int>(nextRandomUnit() * 3.0f) % 3, 2);

    setBool("reverse_on", nextRandomUnit() > 0.45f);
    setFloat("reverse_amt", 0.20f + nextRandomUnit() * 0.50f);
    setFloat("tapestop_amt", 0.15f + nextRandomUnit() * 0.50f);

    setBool("fat_on", true);
    setFloat("fat_drive", 0.25f + nextRandomUnit() * 0.60f);
    setFloat("filter_cutoff", 3500.0f + nextRandomUnit() * 14500.0f);
}

juce::AudioProcessorEditor* PonyBeatbreakerAudioProcessor::createEditor()
{
    return new PonyBeatbreakerAudioProcessorEditor(*this);
}

bool PonyBeatbreakerAudioProcessor::hasEditor() const { return true; }
const juce::String PonyBeatbreakerAudioProcessor::getName() const { return JucePlugin_Name; }
bool PonyBeatbreakerAudioProcessor::acceptsMidi() const { return false; }
bool PonyBeatbreakerAudioProcessor::producesMidi() const { return false; }
bool PonyBeatbreakerAudioProcessor::isMidiEffect() const { return false; }
double PonyBeatbreakerAudioProcessor::getTailLengthSeconds() const { return 0.5; }
int PonyBeatbreakerAudioProcessor::getNumPrograms() { return static_cast<int>(presets.size()); }
int PonyBeatbreakerAudioProcessor::getCurrentProgram() { return currentPresetIndex.load(); }

void PonyBeatbreakerAudioProcessor::setCurrentProgram(int index)
{
    applyPreset(index);
}

const juce::String PonyBeatbreakerAudioProcessor::getProgramName(int index)
{
    if (index >= 0 && index < static_cast<int>(presets.size()))
        return juce::String(juce::CharPointer_UTF8(presets[static_cast<size_t>(index)].name));
    return {};
}

void PonyBeatbreakerAudioProcessor::changeProgramName(int, const juce::String&) {}

void PonyBeatbreakerAudioProcessor::applyPreset(int index)
{
    if (index < 0 || index >= static_cast<int>(presets.size()))
        return;

    currentPresetIndex.store(index);
    const auto& p = presets[static_cast<size_t>(index)];
    resetTransientState();

    auto setBool = [this](const char* id, bool val) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(val ? 1.0f : 0.0f);
    };

    auto setFloat = [this](const char* id, float val) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1(val));
    };

    auto setChoice = [this](const char* id, int choiceIdx, int maxIdx) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(static_cast<float>(choiceIdx) / static_cast<float>(maxIdx));
    };

    setBool("warp_on", p.warpOn);
    setFloat("warp_depth", p.warpDepth);
    setBool("pitch_on", p.pitchOn);
    setFloat("pitch_amt", p.pitchAmount);
    setChoice("pitch_scale", p.pitchScaleIdx, 3);
    setBool("earflip_on", p.earFlipOn);
    setFloat("earflip_spd", p.earFlipSpeed);
    setFloat("stereo_width", p.stereoWidth);
    setBool("stutter_on", p.stutterOn);
    setFloat("stutter_chop", p.stutterChop);
    setChoice("stutter_grid", p.stutterGridIdx, 2);
    setBool("reverse_on", p.reverseOn);
    setFloat("reverse_amt", p.reverseAmt);
    setFloat("tapestop_amt", p.tapeStopAmt);
    setBool("fat_on", p.fatOn);
    setFloat("fat_drive", p.fatDrive);
    setFloat("filter_cutoff", p.filterCutoffHz);
    setFloat("organic_chaos", p.organicChaos);
    setFloat("dry_wet", p.dryWetMix);
}

void PonyBeatbreakerAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PonyBeatbreakerAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PonyBeatbreakerAudioProcessor();
}
