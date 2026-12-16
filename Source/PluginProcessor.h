#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <vector>

struct PresetSpec
{
    const char* name;
    bool warpOn;
    float warpDepth;
    bool pitchOn;
    float pitchAmount;
    int pitchScaleIdx;    // 0=Минор, 1=Пентатоника, 2=Октавы, 3=Квинты
    bool earFlipOn;
    float earFlipSpeed;
    float stereoWidth;
    bool stutterOn;
    float stutterChop;
    int stutterGridIdx;   // 0=1/8, 1=1/16, 2=1/32
    bool reverseOn;
    float reverseAmt;
    float tapeStopAmt;
    bool fatOn;
    float fatDrive;
    float filterCutoffHz;
    float organicChaos;
    float dryWetMix;
};

class PonyBeatbreakerAudioProcessor : public juce::AudioProcessor
{
public:
    PonyBeatbreakerAudioProcessor();
    ~PonyBeatbreakerAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
   #endif

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    void randomizeParameters();

    juce::AudioProcessorValueTreeState apvts;

    // Атомарные телеметрические данные для живого UI и осциллографа
    std::atomic<bool> warpActivePulse { false };
    std::atomic<bool> pitchActivePulse { false };
    std::atomic<bool> earFlipActivePulse { false };
    std::atomic<bool> stutterActivePulse { false };
    std::atomic<bool> reverseActivePulse { false };
    std::atomic<bool> fatActivePulse { false };

    std::atomic<float> outputLevelL { 0.0f };
    std::atomic<float> outputLevelR { 0.0f };
    std::atomic<int> currentStep16 { 0 };
    std::atomic<int> currentPresetIndex { 0 };

    static constexpr int scopeSize = 128;
    std::array<std::atomic<float>, scopeSize> scopeSamples;
    std::array<std::atomic<int>, 16> stepActivityFlags; // битмаска событий на каждом из 16 шагов

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void applyPreset(int index);
    void resetTransientState();
    float softClipSample(float x, float ceiling = 0.96f) const noexcept;

    double currentSampleRate = 44100.0;
    uint64_t sampleCounter = 0;
    int scopeWriteIdx = 0;

    juce::SmoothedValue<float> pureBeatSmooth;
    juce::SmoothedValue<float> warpSmooth;
    juce::SmoothedValue<float> pitchSmooth;
    juce::SmoothedValue<float> earFlipSmooth;
    juce::SmoothedValue<float> widthSmooth;
    juce::SmoothedValue<float> stutterSmooth;
    juce::SmoothedValue<float> reverseSmooth;
    juce::SmoothedValue<float> tapeStopSmooth;
    juce::SmoothedValue<float> fatSmooth;
    juce::SmoothedValue<float> cutoffSmooth;
    juce::SmoothedValue<float> chaosSmooth;
    juce::SmoothedValue<float> dryWetSmooth;
    juce::SmoothedValue<float> outGainSmooth;

    juce::dsp::LinkwitzRileyFilter<float> lowpass120;
    juce::dsp::LinkwitzRileyFilter<float> highpass120;

    juce::dsp::StateVariableTPTFilter<float> toneFilter;
    float lastFilterCutoff = 18000.0f;

    std::vector<float> delayBufferL;
    std::vector<float> delayBufferR;
    int writePos = 0;
    int loopLengthSamples = 1024;
    int loopReadPos = 0;

    // Состояние Reverse и Tape Stop
    bool isReversing = false;
    int reverseReadPos = 0;
    int reverseLengthSamples = 2048;
    bool isTapeStopping = false;
    float tapeStopPos = 0.0f;
    float tapeStopSpeed = 1.0f;

    float panPhase = 0.0f;
    float pitchRatioCurrent = 1.0f;
    float pitchRatioTarget = 1.0f;
    uint32_t rngState = 0x5EED1234u;

    float nextRandomUnit() noexcept;

    static const std::array<PresetSpec, 18> presets;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PonyBeatbreakerAudioProcessor)
};
