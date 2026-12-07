#pragma once
#include <JuceHeader.h>

class FuryLookAndFeel : public juce::LookAndFeel_V4 {
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h, float pos, float startA, float endA, juce::Slider&) override {
        float r = std::min(w, h) * 0.43f;
        float cx = x + w * 0.5f, cy = y + h * 0.5f;
        float ang = startA + pos * (endA - startA);

        g.setColour(juce::Colour(0xaa000000));
        g.fillEllipse(cx - r - 4, cy - r - 2, (r + 4) * 2, (r + 4) * 2);

        juce::Path track;
        track.addCentredArc(cx, cy, r + 5, r + 5, 0.0f, startA, endA, true);
        g.setColour(juce::Colour(0xff27272a));
        g.strokePath(track, juce::PathStrokeType(4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        if (pos > 0.005f) {
            juce::Path glow, val;
            glow.addCentredArc(cx, cy, r + 5, r + 5, 0.0f, startA, ang, true);
            val.addCentredArc(cx, cy, r + 5, r + 5, 0.0f, startA, ang, true);
            g.setColour(juce::Colour(0x55ff2200));
            g.strokePath(glow, juce::PathStrokeType(11.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.setColour(juce::Colour(0xffff2e1a));
            g.strokePath(val, juce::PathStrokeType(4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        juce::ColourGradient grad(juce::Colour(0xff2b2b30), cx - r, cy - r, juce::Colour(0xff101012), cx + r, cy + r, false);
        g.setGradientFill(grad);
        g.fillEllipse(cx - r, cy - r, r * 2, r * 2);
        g.setColour(juce::Colour(0xff52525b));
        g.drawEllipse(cx - r, cy - r, r * 2, r * 2, 1.8f);

        juce::Path ptr;
        ptr.addRoundedRectangle(-2.2f, -r + 5.0f, 4.4f, r * 0.42f, 2.0f);
        ptr.applyTransform(juce::AffineTransform::rotation(ang).translated(cx, cy));
        g.setColour(juce::Colour(0xffff3b1f));
        g.fillPath(ptr);
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& b, const juce::Colour&, bool isOver, bool) override {
        auto bounds = b.getLocalBounds().toFloat().reduced(1.0f);
        bool on = b.getToggleState();
        if (on) {
            g.setColour(juce::Colour(0x55ff1e00));
            g.fillRoundedRectangle(bounds.expanded(2.0f), 3.0f);
            g.setColour(juce::Colour(0xffe11d1d));
            g.fillRoundedRectangle(bounds, 2.0f);
        } else {
            g.setColour(isOver ? juce::Colour(0xff261414) : juce::Colour(0xff141416));
            g.fillRoundedRectangle(bounds, 2.0f);
        }
        g.setColour(on ? juce::Colour(0xffff6b5b) : juce::Colour(0xff7f1d1d));
        g.drawRoundedRectangle(bounds, 2.0f, 1.2f);
    }
};
