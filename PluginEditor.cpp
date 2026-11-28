#include "PluginEditor.h"

StyrEditor::StyrEditor(StyrProcessor& p) : juce::AudioProcessorEditor(p), rig(p)
{
    setLookAndFeel(&lnf);
    addAndMakeVisible(rig);
    setResizable(true, true);
    setResizeLimits(500, 542, 1500, 1626);
    getConstrainer()->setFixedAspectRatio(1000.0 / 1084.0);
    setSize(750, 813);
}

StyrEditor::~StyrEditor() { setLookAndFeel(nullptr); }

void StyrEditor::resized()
{
    // the whole UI is laid out on a fixed 1000 x 1084 canvas and scaled to the window
    rig.setBounds(0, 0, 1000, 1084);
    rig.setTransform(juce::AffineTransform::scale((float) getWidth() / 1000.0f));
}
