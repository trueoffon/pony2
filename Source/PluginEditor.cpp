#include "PluginEditor.h"

static juce::String utf8Str(const char* text)
{
    return juce::String(juce::CharPointer_UTF8(text));
}

static juce::Font makeFont(float height, bool bold = false)
{
    auto opts = juce::FontOptions().withHeight(height);
    if (bold)
        opts = opts.withStyle("Bold");
    return juce::Font(opts);
}

CyberLookAndFeel::CyberLookAndFeel()
{
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff131726));
    setColour(juce::ComboBox::textColourId, juce::Colour(0xffeef2ff));
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff38bdf8));
    setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff38bdf8));

    setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff0f1320));
    setColour(juce::PopupMenu::textColourId, juce::Colour(0xffeef2ff));
    setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xff0284c7));
    setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);

    setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe0f2fe));
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff0b0e17));
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff1e293b));
}

void CyberLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle,
                                        float rotaryEndAngle, juce::Slider& slider)
{
    const float radius = juce::jmin(static_cast<float>(width), static_cast<float>(height)) * 0.5f - 5.0f;
    const float centreX = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float centreY = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    auto accent = slider.findColour(juce::Slider::thumbColourId);

    // Р’РЅРµС€РЅРµРµ РЅРµРѕРЅРѕРІРѕРµ СЃРІРµС‡РµРЅРёРµ РґСѓРіРё
    juce::Path bgArc;
    bgArc.addCentredArc(centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff1e293b));
    g.strokePath(bgArc, juce::PathStrokeType(4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (sliderPos > 0.005f)
    {
        juce::Path glowArc;
        glowArc.addCentredArc(centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(accent.withAlpha(0.28f));
        g.strokePath(glowArc, juce::PathStrokeType(8.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour(accent);
        g.strokePath(glowArc, juce::PathStrokeType(4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // РњРµС‚Р°Р»Р»РёС‡РµСЃРєРёР№ РєРѕСЂРїСѓСЃ СЂСѓС‡РєРё
    const float capR = radius - 6.5f;
    juce::ColourGradient capGrad(juce::Colour(0xff262f47), centreX - capR, centreY - capR,
                                 juce::Colour(0xff0d111c), centreX + capR, centreY + capR, true);
    g.setGradientFill(capGrad);
    g.fillEllipse(centreX - capR, centreY - capR, capR * 2.0f, capR * 2.0f);

    g.setColour(accent.withAlpha(0.55f));
    g.drawEllipse(centreX - capR, centreY - capR, capR * 2.0f, capR * 2.0f, 1.3f);

    // Р РёСЃРєР°-СѓРєР°Р·Р°С‚РµР»СЊ РЅР° СЂСѓС‡РєРµ
    juce::Path pointer;
    const float pointerLen = capR * 0.65f;
    const float pointerThick = 2.6f;
    pointer.addRoundedRectangle(-pointerThick * 0.5f, -capR + 2.5f, pointerThick, pointerLen, 1.2f);
    pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));

    g.setColour(juce::Colours::white);
    g.fillPath(pointer);
}

void CyberLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float, float,
                                        const juce::Slider::SliderStyle, juce::Slider& slider)
{
    const float trackH = 9.0f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float left = static_cast<float>(x) + 6.0f;
    const float right = static_cast<float>(x + width) - 6.0f;
    const float trackW = juce::jmax(10.0f, right - left);

    g.setColour(juce::Colour(0xff090d16));
    g.fillRoundedRectangle(left, cy - trackH * 0.5f, trackW, trackH, trackH * 0.5f);

    g.setColour(juce::Colour(0xff26324d));
    g.drawRoundedRectangle(left, cy - trackH * 0.5f, trackW, trackH, trackH * 0.5f, 1.0f);

    const float clampedPos = juce::jlimit(left, right, sliderPos);
    const float fillW = clampedPos - left;
    if (fillW > 1.0f)
    {
        auto startCol = slider.findColour(juce::Slider::trackColourId);
        auto endCol   = slider.findColour(juce::Slider::thumbColourId);
        juce::ColourGradient grad(startCol, left, cy, endCol, clampedPos, cy, false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(left, cy - trackH * 0.5f, fillW, trackH, trackH * 0.5f);
    }

    const float thumbW = 14.0f;
    const float thumbH = 20.0f;
    auto thumbRect = juce::Rectangle<float>(clampedPos - thumbW * 0.5f, cy - thumbH * 0.5f, thumbW, thumbH);
    g.setColour(slider.findColour(juce::Slider::thumbColourId).withAlpha(0.35f));
    g.fillRoundedRectangle(thumbRect.expanded(3.0f), 5.0f);

    g.setColour(juce::Colour(0xfff8fafc));
    g.fillRoundedRectangle(thumbRect, 4.0f);
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    g.drawRoundedRectangle(thumbRect, 4.0f, 2.0f);
}

void CyberLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                            const juce::Colour& backgroundColour,
                                            bool shouldDrawButtonAsHighlighted,
                                            bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    const bool isOn = button.getToggleState();

    juce::Colour baseCol = isOn
        ? button.findColour(juce::TextButton::buttonOnColourId)
        : backgroundColour;

    if (shouldDrawButtonAsDown)
        baseCol = baseCol.darker(0.18f);
    else if (shouldDrawButtonAsHighlighted)
        baseCol = baseCol.brighter(0.15f);

    if (isOn)
    {
        g.setColour(baseCol.withAlpha(0.30f));
        g.fillRoundedRectangle(bounds.expanded(2.5f), 7.0f);
    }

    juce::ColourGradient grad(baseCol.brighter(0.16f), bounds.getX(), bounds.getY(),
                              baseCol.darker(0.22f), bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(bounds, 6.0f);

    g.setColour(isOn ? baseCol.brighter(0.55f) : juce::Colour(0xff334155));
    g.drawRoundedRectangle(bounds, 6.0f, 1.3f);
}

void CyberLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                    int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);
    g.setColour(juce::Colour(0xff111625));
    g.fillRoundedRectangle(bounds, 6.0f);

    g.setColour(juce::Colour(0xff334155));
    g.drawRoundedRectangle(bounds, 6.0f, 1.2f);

    juce::Path arrow;
    const float cx = static_cast<float>(buttonX) + static_cast<float>(buttonW) * 0.5f;
    const float cy = static_cast<float>(buttonY) + static_cast<float>(buttonH) * 0.5f;
    arrow.addTriangle(cx - 4.5f, cy - 2.0f, cx + 4.5f, cy - 2.0f, cx, cy + 3.0f);
    g.setColour(juce::Colour(0xff38bdf8));
    g.fillPath(arrow);
}

PonyBeatbreakerAudioProcessorEditor::PonyBeatbreakerAudioProcessorEditor(PonyBeatbreakerAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setLookAndFeel(&cyberLookAndFeel);
    setSize(980, 675);

    titleLabel.setText("PONY BEATBREAKER // CYBER-RACK", juce::dontSendNotification);
    titleLabel.setFont(makeFont(21.0f, true));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff8fafc));
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText(utf8Str(u8"РќР•Р™Р Рћ-Р“Р›РРўР§ Р РЎРђРўРЈР РђР¦РРЇ // 6 DSP-РњРћР”РЈР›Р•Р™ + РћРЎР¦РР›Р›РћР“Р РђР¤"), juce::dontSendNotification);
    subtitleLabel.setFont(makeFont(11.0f, true));
    subtitleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff38bdf8));
    addAndMakeVisible(subtitleLabel);

    for (int i = 0; i < audioProcessor.getNumPrograms(); ++i)
        presetBox.addItem(audioProcessor.getProgramName(i), i + 1);

    presetBox.setSelectedId(audioProcessor.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.onChange = [this]() {
        const int idx = presetBox.getSelectedId() - 1;
        if (idx >= 0)
            audioProcessor.setCurrentProgram(idx);
    };
    addAndMakeVisible(presetBox);

    auto styleTopBtn = [this](juce::TextButton& b, juce::Colour bg, juce::Colour onCol) {
        b.setColour(juce::TextButton::buttonColourId, bg);
        b.setColour(juce::TextButton::buttonOnColourId, onCol);
        b.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        addAndMakeVisible(b);
    };

    styleTopBtn(prevPresetBtn, juce::Colour(0xff1e293b), juce::Colour(0xff38bdf8));
    styleTopBtn(nextPresetBtn, juce::Colour(0xff1e293b), juce::Colour(0xff38bdf8));

    prevPresetBtn.onClick = [this]() {
        const int total = audioProcessor.getNumPrograms();
        const int cur = presetBox.getSelectedId() - 1;
        presetBox.setSelectedId(((cur - 1 + total) % total) + 1, juce::sendNotification);
    };
    nextPresetBtn.onClick = [this]() {
        const int total = audioProcessor.getNumPrograms();
        const int cur = presetBox.getSelectedId() - 1;
        presetBox.setSelectedId(((cur + 1) % total) + 1, juce::sendNotification);
    };

    randomBtn.setButtonText(utf8Str(u8"Р РђРќР”РћРњ"));
    styleTopBtn(randomBtn, juce::Colour(0xff4c1d95), juce::Colour(0xff8b5cf6));
    randomBtn.onClick = [this]() { audioProcessor.randomizeParameters(); };

    pureBeatButton.setButtonText(utf8Str(u8"PURE BEAT (Р§РРЎРўР«Р™)"));
    pureBeatButton.setClickingTogglesState(true);
    styleTopBtn(pureBeatButton, juce::Colour(0xff1e293b), juce::Colour(0xfff43f5e));

    organicLeftLabel.setText(utf8Str(u8"РћР Р“РђРќРРљРђ"), juce::dontSendNotification);
    organicLeftLabel.setFont(makeFont(13.0f, true));
    organicLeftLabel.setColour(juce::Label::textColourId, juce::Colour(0xff2dd4bf));
    addAndMakeVisible(organicLeftLabel);

    chaosRightLabel.setText(utf8Str(u8"РҐРђРћРЎ"), juce::dontSendNotification);
    chaosRightLabel.setFont(makeFont(13.0f, true));
    chaosRightLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff43f5e));
    chaosRightLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(chaosRightLabel);

    chaosSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    chaosSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 22);
    chaosSlider.setColour(juce::Slider::trackColourId, juce::Colour(0xff2dd4bf));
    chaosSlider.setColour(juce::Slider::thumbColourId, juce::Colour(0xfff43f5e));
    addAndMakeVisible(chaosSlider);

    auto setupKnob = [this](juce::Slider& k, juce::Label& lbl, const char* txt, juce::Colour col, const char* suffix = "") {
        k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        k.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
        k.setColour(juce::Slider::thumbColourId, col);
        if (suffix != nullptr && suffix[0] != '\0')
            k.setTextValueSuffix(suffix);
        addAndMakeVisible(k);

        lbl.setText(utf8Str(txt), juce::dontSendNotification);
        lbl.setFont(makeFont(11.0f, true));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xffcbd5e1));
        lbl.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(lbl);
    };

    auto setupModuleBtn = [this](juce::TextButton& b, const char* title, juce::Colour accent) {
        b.setButtonText(utf8Str(title));
        b.setClickingTogglesState(true);
        b.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff161e31));
        b.setColour(juce::TextButton::buttonOnColourId, accent.darker(0.25f));
        addAndMakeVisible(b);
    };

    // 1. TEMPO WARP
    setupModuleBtn(warpToggle, u8"1. TEMPO WARP (Р›Р•РќРўРђ)", juce::Colour(0xff38bdf8));
    setupKnob(warpDepthKnob, warpKnobLbl, u8"Р“Р›РЈР‘РРќРђ", juce::Colour(0xff38bdf8));

    // 2. CHAOS PITCH
    setupModuleBtn(pitchToggle, u8"2. CHAOS PITCH (Р›РђР”)", juce::Colour(0xffa855f7));
    setupKnob(pitchAmtKnob, pitchKnobLbl, u8"РЎРўРЈРџР•РќР", juce::Colour(0xffa855f7));
    pitchScaleBox.addItem(utf8Str(u8"РњРёРЅРѕСЂ"), 1);
    pitchScaleBox.addItem(utf8Str(u8"РџРµРЅС‚Р°С‚РѕРЅРёРєР°"), 2);
    pitchScaleBox.addItem(utf8Str(u8"РћРєС‚Р°РІС‹"), 3);
    pitchScaleBox.addItem(utf8Str(u8"РљРІРёРЅС‚С‹"), 4);
    pitchScaleBox.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(pitchScaleBox);

    // 3. EAR FLIP
    setupModuleBtn(earFlipToggle, u8"3. EAR FLIP (РЎРўР•Р Р•Рћ)", juce::Colour(0xff2dd4bf));
    setupKnob(earFlipSpdKnob, earFlipSpdLbl, u8"РЎРљРћР РћРЎРўР¬", juce::Colour(0xff2dd4bf));
    setupKnob(stereoWidthKnob, stereoWidthLbl, u8"РЁРР РРќРђ", juce::Colour(0xff5eead4));

    // 4. STUTTER & GATE
    setupModuleBtn(stutterToggle, u8"4. STUTTER & GATE", juce::Colour(0xfff43f5e));
    setupKnob(stutterChopKnob, stutterChopLbl, u8"РџР›РћРўРќРћРЎРўР¬", juce::Colour(0xfff43f5e));
    stutterGridBox.addItem("1/8", 1);
    stutterGridBox.addItem("1/16", 2);
    stutterGridBox.addItem("1/32", 3);
    stutterGridBox.setSelectedId(2, juce::dontSendNotification);
    addAndMakeVisible(stutterGridBox);

    // 5. REVERSE & TAPE STOP
    setupModuleBtn(reverseToggle, u8"5. REVERSE & STOP", juce::Colour(0xfffbbf24));
    setupKnob(reverseAmtKnob, reverseAmtLbl, u8"Р Р•Р’Р•Р РЎ", juce::Colour(0xfffbbf24));
    setupKnob(tapeStopKnob, tapeStopLbl, u8"РЎРўРћРџ Р›Р•РќРўР«", juce::Colour(0xfff59e0b));

    // 6. SATURATION & FILTER
    setupModuleBtn(fatToggle, u8"6. SATURATION & FILTER", juce::Colour(0xfffb923c));
    setupKnob(fatDriveKnob, fatDriveLbl, u8"РЎРђРўРЈР РђР¦РРЇ", juce::Colour(0xfffb923c));
    setupKnob(filterCutoffKnob, filterCutoffLbl, u8"РЎР Р•Р— Р¤РР›Р¬РўР Рђ", juce::Colour(0xfffef08a), " Hz");

    // РњР°СЃС‚РµСЂ-СЃРµРєС†РёСЏ
    setupKnob(dryWetKnob, dryWetLbl, u8"DRY / WET", juce::Colour(0xff38bdf8));
    setupKnob(outGainKnob, outGainLbl, u8"Р’Р«РҐРћР” (РґР‘)", juce::Colour(0xff4ade80), " dB");

    auto& apvts = audioProcessor.apvts;
    pureBeatAtt = std::make_unique<ButtonAttachment>(apvts, "pure_beat", pureBeatButton);
    chaosAtt = std::make_unique<SliderAttachment>(apvts, "organic_chaos", chaosSlider);

    warpToggleAtt = std::make_unique<ButtonAttachment>(apvts, "warp_on", warpToggle);
    warpDepthAtt = std::make_unique<SliderAttachment>(apvts, "warp_depth", warpDepthKnob);

    pitchToggleAtt = std::make_unique<ButtonAttachment>(apvts, "pitch_on", pitchToggle);
    pitchAmtAtt = std::make_unique<SliderAttachment>(apvts, "pitch_amt", pitchAmtKnob);
    pitchScaleAtt = std::make_unique<ComboBoxAttachment>(apvts, "pitch_scale", pitchScaleBox);

    earFlipToggleAtt = std::make_unique<ButtonAttachment>(apvts, "earflip_on", earFlipToggle);
    earFlipSpdAtt = std::make_unique<SliderAttachment>(apvts, "earflip_spd", earFlipSpdKnob);
    stereoWidthAtt = std::make_unique<SliderAttachment>(apvts, "stereo_width", stereoWidthKnob);

    stutterToggleAtt = std::make_unique<ButtonAttachment>(apvts, "stutter_on", stutterToggle);
    stutterChopAtt = std::make_unique<SliderAttachment>(apvts, "stutter_chop", stutterChopKnob);
    stutterGridAtt = std::make_unique<ComboBoxAttachment>(apvts, "stutter_grid", stutterGridBox);

    reverseToggleAtt = std::make_unique<ButtonAttachment>(apvts, "reverse_on", reverseToggle);
    reverseAmtAtt = std::make_unique<SliderAttachment>(apvts, "reverse_amt", reverseAmtKnob);
    tapeStopAtt = std::make_unique<SliderAttachment>(apvts, "tapestop_amt", tapeStopKnob);

    fatToggleAtt = std::make_unique<ButtonAttachment>(apvts, "fat_on", fatToggle);
    fatDriveAtt = std::make_unique<SliderAttachment>(apvts, "fat_drive", fatDriveKnob);
    filterCutoffAtt = std::make_unique<SliderAttachment>(apvts, "filter_cutoff", filterCutoffKnob);

    dryWetAtt = std::make_unique<SliderAttachment>(apvts, "dry_wet", dryWetKnob);
    outGainAtt = std::make_unique<SliderAttachment>(apvts, "out_gain", outGainKnob);

    startTimerHz(30);
}

PonyBeatbreakerAudioProcessorEditor::~PonyBeatbreakerAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void PonyBeatbreakerAudioProcessorEditor::timerCallback()
{
    repaint();
}

void PonyBeatbreakerAudioProcessorEditor::paint(juce::Graphics& g)
{
    // РўС‘РјРЅС‹Р№ С‚РµС…РЅРѕ-РєРѕСЂРїСѓСЃ СЃ РєР°СЂР±РѕРЅРѕРІРѕР№ СЃРµС‚РєРѕР№
    juce::ColourGradient bgGrad(juce::Colour(0xff0b0f19), 0.0f, 0.0f,
                                juce::Colour(0xff05070c), 0.0f, static_cast<float>(getHeight()), false);
    g.setGradientFill(bgGrad);
    g.fillAll();

    // РўРѕРЅРєР°СЏ РєРёР±РµСЂ-СЃРµС‚РєР° РЅР° С„РѕРЅРµ
    g.setColour(juce::Colour(0xff131b2e).withAlpha(0.45f));
    for (int gx = 0; gx < getWidth(); gx += 24)
        g.drawVerticalLine(gx, 0.0f, static_cast<float>(getHeight()));
    for (int gy = 0; gy < getHeight(); gy += 24)
        g.drawHorizontalLine(gy, 0.0f, static_cast<float>(getWidth()));

    auto outerFrame = getLocalBounds().toFloat().reduced(10.0f);
    g.setColour(juce::Colour(0xff0f1523).withAlpha(0.92f));
    g.fillRoundedRectangle(outerFrame, 14.0f);
    g.setColour(juce::Colour(0xff26344f));
    g.drawRoundedRectangle(outerFrame, 14.0f, 1.5f);

    // Р‘РѕРєРѕРІС‹Рµ "СЂСЌРєРѕРІС‹Рµ СѓС€Рё" СЃ РІРёРЅС‚Р°РјРё
    g.setColour(juce::Colour(0xff1e293b));
    for (float sy : { 26.0f, static_cast<float>(getHeight() - 26) })
    {
        for (float sx : { 22.0f, static_cast<float>(getWidth() - 22) })
        {
            g.fillEllipse(sx - 4.5f, sy - 4.5f, 9.0f, 9.0f);
            g.setColour(juce::Colour(0xff475569));
            g.drawLine(sx - 2.5f, sy - 2.5f, sx + 2.5f, sy + 2.5f, 1.2f);
            g.setColour(juce::Colour(0xff1e293b));
        }
    }

    // Р”РёСЃРїР»РµР№ С‚РµР»РµРјРµС‚СЂРёРё (РћСЃС†РёР»Р»РѕРіСЂР°С„ + 16-С€Р°РіРѕРІР°СЏ РјР°С‚СЂРёС†Р°)
    auto displayRect = juce::Rectangle<float>(24.0f, 74.0f, static_cast<float>(getWidth() - 48), 96.0f);
    g.setColour(juce::Colour(0xff070a12));
    g.fillRoundedRectangle(displayRect, 10.0f);
    g.setColour(juce::Colour(0xff1e3a5f));
    g.drawRoundedRectangle(displayRect, 10.0f, 1.4f);

    // Р›РµРІР°СЏ С‡Р°СЃС‚СЊ РґРёСЃРїР»РµСЏ: Р–РёРІРѕР№ РѕСЃС†РёР»Р»РѕРіСЂР°С„
    auto scopeRect = displayRect.withWidth(displayRect.getWidth() * 0.56f).reduced(10.0f, 8.0f);
    g.setColour(juce::Colour(0xff111c30));
    g.drawHorizontalLine(static_cast<int>(scopeRect.getCentreY()), scopeRect.getX(), scopeRect.getRight());

    juce::Path wavePath;
    const int nScope = PonyBeatbreakerAudioProcessor::scopeSize;
    for (int i = 0; i < nScope; ++i)
    {
        const float normX = static_cast<float>(i) / static_cast<float>(nScope - 1);
        const float sampleVal = juce::jlimit(-1.0f, 1.0f, audioProcessor.scopeSamples[static_cast<size_t>(i)].load());
        const float px = scopeRect.getX() + normX * scopeRect.getWidth();
        const float py = scopeRect.getCentreY() - sampleVal * (scopeRect.getHeight() * 0.46f);
        if (i == 0)
            wavePath.startNewSubPath(px, py);
        else
            wavePath.lineTo(px, py);
    }

    g.setColour(juce::Colour(0xff38bdf8).withAlpha(0.25f));
    g.strokePath(wavePath, juce::PathStrokeType(4.5f));
    g.setColour(juce::Colour(0xff38bdf8));
    g.strokePath(wavePath, juce::PathStrokeType(1.8f));

    g.setColour(juce::Colour(0xff64748b));
    g.setFont(makeFont(10.0f, true));
    g.drawText(utf8Str(u8"LIVE OSCILLOSCOPE // BASS SAFE < 120 Р“С†"),
               static_cast<int>(scopeRect.getX()), static_cast<int>(scopeRect.getY()), 260, 14, juce::Justification::centredLeft);

    // РџСЂР°РІР°СЏ С‡Р°СЃС‚СЊ РґРёСЃРїР»РµСЏ: 16-С€Р°РіРѕРІС‹Р№ РјР°С‚СЂРёС‡РЅС‹Р№ СЃРµРєРІРµРЅСЃРѕСЂ СЃРѕР±С‹С‚РёР№
    auto matrixRect = displayRect.withLeft(scopeRect.getRight() + 14.0f).reduced(8.0f, 8.0f);
    g.setColour(juce::Colour(0xff64748b));
    g.drawText(utf8Str(u8"16-STEP CHAOS MATRIX (PITCH / STUTTER / REV / STOP)"),
               static_cast<int>(matrixRect.getX()), static_cast<int>(matrixRect.getY()),
               static_cast<int>(matrixRect.getWidth()), 14, juce::Justification::centredLeft);

    const int activeStep = audioProcessor.currentStep16.load();
    const float cellW = (matrixRect.getWidth() - 15.0f * 3.0f) / 16.0f;
    const float cellY = matrixRect.getY() + 20.0f;
    const float cellH = matrixRect.getHeight() - 24.0f;

    for (int s = 0; s < 16; ++s)
    {
        const float cx = matrixRect.getX() + static_cast<float>(s) * (cellW + 3.0f);
        auto cell = juce::Rectangle<float>(cx, cellY, cellW, cellH);

        const int stepBits = audioProcessor.stepActivityFlags[static_cast<size_t>(s)].load();
        const bool isCurrent = (s == activeStep);

        g.setColour(isCurrent ? juce::Colour(0xff1e293b) : juce::Colour(0xff0d1322));
        g.fillRoundedRectangle(cell, 4.0f);
        g.setColour(isCurrent ? juce::Colour(0xff38bdf8) : juce::Colour(0xff1e293b));
        g.drawRoundedRectangle(cell, 4.0f, isCurrent ? 1.5f : 1.0f);

        // 4 РјРёРЅРё-СЃРІРµС‚РѕРґРёРѕРґР° РІРЅСѓС‚СЂРё С€Р°РіР° (Pitch, Stutter, Reverse, TapeStop)
        const float dotH = (cellH - 12.0f) / 4.0f;
        const juce::Colour dotCols[4] = {
            juce::Colour(0xffa855f7), // Pitch
            juce::Colour(0xfff43f5e), // Stutter
            juce::Colour(0xfffbbf24), // Reverse
            juce::Colour(0xff2dd4bf)  // TapeStop
        };

        for (int b = 0; b < 4; ++b)
        {
            const bool bitOn = (stepBits & (1 << b)) != 0;
            auto dRect = juce::Rectangle<float>(cx + 3.0f, cellY + 3.0f + static_cast<float>(b) * (dotH + 2.0f),
                                                cellW - 6.0f, dotH);
            g.setColour(bitOn ? dotCols[b] : juce::Colour(0xff172033));
            g.fillRoundedRectangle(dRect, 2.0f);
        }
    }

    // РџР°РЅРµР»СЊ РћСЂРіР°РЅРёРєР° <-> РҐР°РѕСЃ
    auto chaosBar = juce::Rectangle<float>(24.0f, 180.0f, static_cast<float>(getWidth() - 48), 40.0f);
    g.setColour(juce::Colour(0xff111726));
    g.fillRoundedRectangle(chaosBar, 8.0f);
    g.setColour(juce::Colour(0xff293548));
    g.drawRoundedRectangle(chaosBar, 8.0f, 1.0f);

    // 6 СЂСЌРєРѕРІС‹С… СЃС‚РѕРµРє (2 СЂСЏРґР° РїРѕ 3 РєР°СЂС‚РѕС‡РєРё)
    struct RackCard { bool active; juce::Colour col; };
    RackCard racks[6] = {
        { audioProcessor.warpActivePulse.load(),    juce::Colour(0xff38bdf8) },
        { audioProcessor.pitchActivePulse.load(),   juce::Colour(0xffa855f7) },
        { audioProcessor.earFlipActivePulse.load(), juce::Colour(0xff2dd4bf) },
        { audioProcessor.stutterActivePulse.load(), juce::Colour(0xfff43f5e) },
        { audioProcessor.reverseActivePulse.load(), juce::Colour(0xfffbbf24) },
        { audioProcessor.fatActivePulse.load(),     juce::Colour(0xfffb923c) }
    };

    const float gridTop = 232.0f;
    const float colGap = 12.0f;
    const float rowGap = 12.0f;
    const float cardW = (static_cast<float>(getWidth() - 48) - colGap * 2.0f) / 3.0f;
    const float cardH = 152.0f;

    for (int idx = 0; idx < 6; ++idx)
    {
        const int colIdx = idx % 3;
        const int rowIdx = idx / 3;
        const float cx = 24.0f + static_cast<float>(colIdx) * (cardW + colGap);
        const float cy = gridTop + static_cast<float>(rowIdx) * (cardH + rowGap);

        auto card = juce::Rectangle<float>(cx, cy, cardW, cardH);
        g.setColour(racks[idx].active ? juce::Colour(0xff131b2e) : juce::Colour(0xff0c111d));
        g.fillRoundedRectangle(card, 10.0f);

        g.setColour(racks[idx].active ? racks[idx].col.withAlpha(0.65f) : juce::Colour(0xff1e293b));
        g.drawRoundedRectangle(card, 10.0f, 1.3f);

        // РќРµРѕРЅРѕРІР°СЏ РІРµСЂС…РЅСЏСЏ РїРѕР»РѕСЃРєР°-РёРЅРґРёРєР°С‚РѕСЂ СЃС‚РѕР№РєРё
        if (racks[idx].active)
        {
            g.setColour(racks[idx].col);
            g.fillRoundedRectangle(cx + 14.0f, cy, cardW - 28.0f, 3.0f, 1.5f);
        }
    }

    // РќРёР¶РЅСЏСЏ РјР°СЃС‚РµСЂ-РїР°РЅРµР»СЊ + СЃС‚РµСЂРµРѕ-РёРЅРґРёРєР°С‚РѕСЂ L/R
    auto masterBar = juce::Rectangle<float>(24.0f, 558.0f, static_cast<float>(getWidth() - 48), 96.0f);
    g.setColour(juce::Colour(0xff0f1624));
    g.fillRoundedRectangle(masterBar, 10.0f);
    g.setColour(juce::Colour(0xff293548));
    g.drawRoundedRectangle(masterBar, 10.0f, 1.2f);

    g.setColour(juce::Colour(0xff94a3b8));
    g.setFont(makeFont(11.5f, true));
    g.drawText(utf8Str(u8"MASTER OUTPUT & SAFETY LIMITER"),
               38, 568, 280, 18, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff64748b));
    g.setFont(makeFont(11.0f, false));
    g.drawText(utf8Str(u8"вЂў Bass Safe: СЃР°Р±-РЅРёР· (< 120 Р“С†) РѕСЃС‚Р°С‘С‚СЃСЏ РјРѕРЅРѕ РІ С†РµРЅС‚СЂРµ\nвЂў Chaos Guard: Р»РёРјРёС‚ 70% РїСЂРё СЃРІСЏР·РєРµ Warp + Stutter\nвЂў Soft Ceiling: РјСЏРіРєРѕРµ РѕРіСЂР°РЅРёС‡РµРЅРёРµ РїРёРєРѕРІ РЅР° РІС‹С…РѕРґРµ"),
               38, 590, 390, 54, juce::Justification::topLeft, true);

    // РЎС‚РµСЂРµРѕ-РёРЅРґРёРєР°С‚РѕСЂС‹ СѓСЂРѕРІРЅСЏ L / R СЃРїСЂР°РІР° РІ РјР°СЃС‚РµСЂ-СЃРµРєС†РёРё
    const float lvlL = juce::jlimit(0.0f, 1.0f, audioProcessor.outputLevelL.load());
    const float lvlR = juce::jlimit(0.0f, 1.0f, audioProcessor.outputLevelR.load());
    const float meterX = static_cast<float>(getWidth() - 250);
    const float meterW = 205.0f;

    auto drawMeter = [&](float yOffset, const char* chLabel, float val) {
        g.setColour(juce::Colour(0xffcbd5e1));
        g.setFont(makeFont(11.0f, true));
        g.drawText(chLabel, static_cast<int>(meterX - 20), static_cast<int>(yOffset - 2), 16, 16, juce::Justification::centred);

        auto bg = juce::Rectangle<float>(meterX, yOffset, meterW, 12.0f);
        g.setColour(juce::Colour(0xff070a12));
        g.fillRoundedRectangle(bg, 4.0f);

        if (val > 0.01f)
        {
            juce::ColourGradient grad(juce::Colour(0xff2dd4bf), meterX, yOffset,
                                      juce::Colour(0xfff43f5e), meterX + meterW, yOffset, false);
            g.setGradientFill(grad);
            g.fillRoundedRectangle(bg.withWidth(meterW * val), 4.0f);
        }
    };

    drawMeter(586.0f, "L", lvlL);
    drawMeter(612.0f, "R", lvlR);
}

void PonyBeatbreakerAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(24);

    // РЁР°РїРєР°
    auto topRow = bounds.removeFromTop(42);
    auto titleArea = topRow.removeFromLeft(330);
    titleLabel.setBounds(titleArea.removeFromTop(24));
    subtitleLabel.setBounds(titleArea);

    pureBeatButton.setBounds(topRow.removeFromRight(165).reduced(0, 2));
    topRow.removeFromRight(8);
    randomBtn.setBounds(topRow.removeFromRight(92).reduced(0, 2));
    topRow.removeFromRight(8);
    nextPresetBtn.setBounds(topRow.removeFromRight(28).reduced(0, 3));
    topRow.removeFromRight(3);
    prevPresetBtn.setBounds(topRow.removeFromRight(28).reduced(0, 3));
    topRow.removeFromRight(6);
    presetBox.setBounds(topRow.reduced(0, 3));

    // РџСЂРѕРїСѓСЃРєР°РµРј РѕР±Р»Р°СЃС‚СЊ РґРёСЃРїР»РµСЏ (74..170)
    bounds.removeFromTop(114);

    // РџР°РЅРµР»СЊ РћСЂРіР°РЅРёРєР° <-> РҐР°РѕСЃ
    auto chaosRow = bounds.removeFromTop(40).reduced(12, 6);
    organicLeftLabel.setBounds(chaosRow.removeFromLeft(88));
    chaosRightLabel.setBounds(chaosRow.removeFromRight(52));
    chaosSlider.setBounds(chaosRow);

    bounds.removeFromTop(12);

    // 6 РєР°СЂС‚РѕС‡РµРє РјРѕРґСѓР»РµР№ (2 СЂСЏРґР° РїРѕ 3)
    const int colGap = 12;
    const int rowGap = 12;
    const int cardW = (bounds.getWidth() - colGap * 2) / 3;
    const int cardH = 152;

    auto getCardBounds = [&](int idx) {
        const int c = idx % 3;
        const int r = idx / 3;
        return juce::Rectangle<int>(bounds.getX() + c * (cardW + colGap),
                                    bounds.getY() + r * (cardH + rowGap),
                                    cardW, cardH).reduced(12, 10);
    };

    // РљР°СЂС‚РѕС‡РєР° 1: TEMPO WARP
    {
        auto c = getCardBounds(0);
        warpToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        warpKnobLbl.setBounds(c.removeFromBottom(16));
        warpDepthKnob.setBounds(c);
    }

    // РљР°СЂС‚РѕС‡РєР° 2: CHAOS PITCH (Knob + Scale ComboBox)
    {
        auto c = getCardBounds(1);
        pitchToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        auto leftHalf = c.removeFromLeft(c.getWidth() / 2);
        pitchKnobLbl.setBounds(leftHalf.removeFromBottom(16));
        pitchAmtKnob.setBounds(leftHalf);

        auto rightHalf = c.reduced(6, 22);
        pitchScaleBox.setBounds(rightHalf.removeFromTop(30));
    }

    // РљР°СЂС‚РѕС‡РєР° 3: EAR FLIP (2 Knobs: Speed + Width)
    {
        auto c = getCardBounds(2);
        earFlipToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        auto leftHalf = c.removeFromLeft(c.getWidth() / 2);
        earFlipSpdLbl.setBounds(leftHalf.removeFromBottom(16));
        earFlipSpdKnob.setBounds(leftHalf);

        stereoWidthLbl.setBounds(c.removeFromBottom(16));
        stereoWidthKnob.setBounds(c);
    }

    // РљР°СЂС‚РѕС‡РєР° 4: STUTTER & GATE (Knob + Grid ComboBox)
    {
        auto c = getCardBounds(3);
        stutterToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        auto leftHalf = c.removeFromLeft(c.getWidth() / 2);
        stutterChopLbl.setBounds(leftHalf.removeFromBottom(16));
        stutterChopKnob.setBounds(leftHalf);

        auto rightHalf = c.reduced(10, 22);
        stutterGridBox.setBounds(rightHalf.removeFromTop(30));
    }

    // РљР°СЂС‚РѕС‡РєР° 5: REVERSE & TAPE STOP (2 Knobs)
    {
        auto c = getCardBounds(4);
        reverseToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        auto leftHalf = c.removeFromLeft(c.getWidth() / 2);
        reverseAmtLbl.setBounds(leftHalf.removeFromBottom(16));
        reverseAmtKnob.setBounds(leftHalf);

        tapeStopLbl.setBounds(c.removeFromBottom(16));
        tapeStopKnob.setBounds(c);
    }

    // РљР°СЂС‚РѕС‡РєР° 6: SATURATION & FILTER (2 Knobs)
    {
        auto c = getCardBounds(5);
        fatToggle.setBounds(c.removeFromTop(30));
        c.removeFromTop(8);
        auto leftHalf = c.removeFromLeft(c.getWidth() / 2);
        fatDriveLbl.setBounds(leftHalf.removeFromBottom(16));
        fatDriveKnob.setBounds(leftHalf);

        filterCutoffLbl.setBounds(c.removeFromBottom(16));
        filterCutoffKnob.setBounds(c);
    }

    // РњР°СЃС‚РµСЂ-СЂСѓС‡РєРё Dry/Wet Рё Output Gain РІ РЅРёР¶РЅРµР№ РїР°РЅРµР»Рё
    auto masterControls = juce::Rectangle<int>(450, 564, 240, 84);
    auto mLeft = masterControls.removeFromLeft(115);
    dryWetLbl.setBounds(mLeft.removeFromBottom(16));
    dryWetKnob.setBounds(mLeft);

    auto mRight = masterControls.removeFromRight(115);
    outGainLbl.setBounds(mRight.removeFromBottom(16));
    outGainKnob.setBounds(mRight);
}
