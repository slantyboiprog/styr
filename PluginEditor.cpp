#include "PluginEditor.h"

StyrEditor::StyrEditor(StyrProcessor& p) : juce::AudioProcessorEditor(p), rig(p)
{
    setLookAndFeel(&lnf);
    addAndMakeVisible(rig);
    setResizable(true, true);
    setResizeLimits(600, 460, 1600, 1226);
    getConstrainer()->setFixedAspectRatio((double) ui::kW / (double) ui::kH);
    setSize(940, 720);
}

StyrEditor::~StyrEditor() { setLookAndFeel(nullptr); }

void StyrEditor::resized()
{
    // the whole UI is laid out on a fixed 1000 x 766 canvas and scaled to the window
    rig.setBounds(0, 0, ui::kW, ui::kH);
    rig.setTransform(juce::AffineTransform::scale((float) getWidth() / (float) ui::kW));
}
