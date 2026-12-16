#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class CyberLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CyberLookAndFeel();

    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider&) override;

    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          const juce::Slider::SliderStyle, juce::Slider&) override;

    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void drawComboBox(juce::Graphics&, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox&) override;
};

class PonyBeatbreakerAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit PonyBeatbreakerAudioProcessorEditor(PonyBeatbreakerAudioProcessor&);
    ~PonyBeatbreakerAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    PonyBeatbreakerAudioProcessor& audioProcessor;
    CyberLookAndFeel cyberLookAndFeel;

    // Шапка
    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::ComboBox presetBox;
    juce::TextButton prevPresetBtn { "<" };
    juce::TextButton nextPresetBtn { ">" };
    juce::TextButton randomBtn { "RANDOM" };
    juce::TextButton pureBeatButton { "PURE BEAT" };

    // Центральный XY/Chaos слайдер
    juce::Slider chaosSlider;
    juce::Label organicLeftLabel;
    juce::Label chaosRightLabel;

    // 6 модулей (2 ряда по 3 стойки с поворотными ручками)
    // 1. TEMPO WARP
    juce::TextButton warpToggle { "TEMPO WARP" };
    juce::Slider warpDepthKnob;
    juce::Label warpKnobLbl;

    // 2. CHAOS PITCH
    juce::TextButton pitchToggle { "CHAOS PITCH" };
    juce::Slider pitchAmtKnob;
    juce::Label pitchKnobLbl;
    juce::ComboBox pitchScaleBox;

    // 3. EAR FLIP
    juce::TextButton earFlipToggle { "EAR FLIP" };
    juce::Slider earFlipSpdKnob;
    juce::Label earFlipSpdLbl;
    juce::Slider stereoWidthKnob;
    juce::Label stereoWidthLbl;

    // 4. STUTTER & GATE
    juce::TextButton stutterToggle { "STUTTER & GATE" };
    juce::Slider stutterChopKnob;
    juce::Label stutterChopLbl;
    juce::ComboBox stutterGridBox;

    // 5. REVERSE & TAPE STOP
    juce::TextButton reverseToggle { "REVERSE & STOP" };
    juce::Slider reverseAmtKnob;
    juce::Label reverseAmtLbl;
    juce::Slider tapeStopKnob;
    juce::Label tapeStopLbl;

    // 6. SATURATION & FILTER
    juce::TextButton fatToggle { "SATURATION & FILTER" };
    juce::Slider fatDriveKnob;
    juce::Label fatDriveLbl;
    juce::Slider filterCutoffKnob;
    juce::Label filterCutoffLbl;

    // Мастер-секция
    juce::Slider dryWetKnob;
    juce::Label dryWetLbl;
    juce::Slider outGainKnob;
    juce::Label outGainLbl;

    using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ButtonAttachment> pureBeatAtt;
    std::unique_ptr<SliderAttachment> chaosAtt;

    std::unique_ptr<ButtonAttachment> warpToggleAtt;
    std::unique_ptr<SliderAttachment> warpDepthAtt;

    std::unique_ptr<ButtonAttachment> pitchToggleAtt;
    std::unique_ptr<SliderAttachment> pitchAmtAtt;
    std::unique_ptr<ComboBoxAttachment> pitchScaleAtt;

    std::unique_ptr<ButtonAttachment> earFlipToggleAtt;
    std::unique_ptr<SliderAttachment> earFlipSpdAtt;
    std::unique_ptr<SliderAttachment> stereoWidthAtt;

    std::unique_ptr<ButtonAttachment> stutterToggleAtt;
    std::unique_ptr<SliderAttachment> stutterChopAtt;
    std::unique_ptr<ComboBoxAttachment> stutterGridAtt;

    std::unique_ptr<ButtonAttachment> reverseToggleAtt;
    std::unique_ptr<SliderAttachment> reverseAmtAtt;
    std::unique_ptr<SliderAttachment> tapeStopAtt;

    std::unique_ptr<ButtonAttachment> fatToggleAtt;
    std::unique_ptr<SliderAttachment> fatDriveAtt;
    std::unique_ptr<SliderAttachment> filterCutoffAtt;

    std::unique_ptr<SliderAttachment> dryWetAtt;
    std::unique_ptr<SliderAttachment> outGainAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PonyBeatbreakerAudioProcessorEditor)
};
