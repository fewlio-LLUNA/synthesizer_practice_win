// =============================================================================
// InfoPanel.cpp
//
// JUCE 8 + Windows での日本語表示が困難なため、当面は paramId のみ表示する
// 簡素な形にしている。将来 Descriptions の英訳を行えば descLabel として
// 解説文も表示できる。
// =============================================================================
#include "InfoPanel.h"

namespace synth {

void InfoPanel::setInfo(const juce::String& paramId, const juce::String& description)
{
    currentParamId = paramId;
    currentDescription = description; // 保持はするが現状は表示しない
    repaint();
}

void InfoPanel::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a1a));
    g.setColour(juce::Colour(0xff3a3a3a));
    g.drawHorizontalLine(0, 0.0f, static_cast<float>(getWidth()));

    auto area = getLocalBounds().reduced(8, 4);

    g.setColour(juce::Colour(0xff555555));
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.drawText("INFO", area.removeFromLeft(40), juce::Justification::topLeft);

    auto paramArea = area.removeFromLeft(220);
    g.setColour(juce::Colour(0xffff8c00));
    g.setFont(juce::Font(juce::FontOptions(12.0f)));
    g.drawText(currentParamId, paramArea, juce::Justification::topLeft);
}

} // namespace synth
