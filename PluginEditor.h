#pragma once
#include "PluginProcessor.h"

namespace ui
{
using namespace juce;
inline Font monoFont(float h)  { return Font(FontOptions("Courier New", h, Font::bold)); }
inline Font serifFont(float h) { return Font(FontOptions("Times New Roman", h, Font::plain)); }
static const Colour cream(0xffd9d3c3), amber(0xffffb347), slotCol[3] = { Colour(0xff7dffa6), Colour(0xffffb040), Colour(0xff5ac8ff) };

//==============================================================================
struct StyrLnF : LookAndFeel_V4
{
    void drawRotarySlider(Graphics& g, int x, int y, int w, int h, float pos, float, float, Slider& s) override
    {
        const bool light = (bool) s.getProperties()["cream"];
        auto area = Rectangle<float>((float) x, (float) y, (float) w, (float) h);
        const float d = jmin(area.getWidth(), area.getHeight()) * 0.74f;
        const auto c = area.getCentre();
        const auto r = Rectangle<float>(d, d).withCentre(c);
        const float a0 = MathConstants<float>::pi * -0.75f, a1 = MathConstants<float>::pi * 0.75f, ang = a0 + pos * (a1 - a0);

        g.setColour(cream.withAlpha(0.55f));
        for (int i = 0; i <= 10; ++i)
        {
            const float a = a0 + (a1 - a0) * (float) i / 10.0f;
            g.drawLine(Line<float>(c.getPointOnCircumference(d * 0.58f, a), c.getPointOnCircumference(d * 0.68f, a)), 1.4f);
        }
        g.setColour(Colours::black.withAlpha(0.55f));
        g.fillEllipse(r.translated(0.0f, d * 0.07f).expanded(d * 0.04f));
        g.setColour(Colour(0xcc000000));
        g.fillEllipse(r.expanded(d * 0.05f));

        g.setGradientFill(ColourGradient(light ? Colour(0xfff3ebd3) : Colour(0xff77777c), r.getX() + d * 0.35f, r.getY() + d * 0.28f,
                                         light ? Colour(0xff6e6650) : Colour(0xff0f0f11), r.getRight(), r.getBottom(), true));
        g.fillEllipse(r);
        g.setColour((light ? Colours::black : Colours::white).withAlpha(0.12f));
        for (int i = 0; i < 36; ++i)                                                  // knurled edge
        {
            const float a = MathConstants<float>::twoPi * (float) i / 36.0f;
            g.drawLine(Line<float>(c.getPointOnCircumference(d * 0.43f, a), c.getPointOnCircumference(d * 0.5f, a)), 1.0f);
        }
        const auto cap = r.reduced(d * 0.16f);
        g.setGradientFill(ColourGradient(light ? Colour(0xffddd3b8) : Colour(0xff4c4c50), cap.getX() + cap.getWidth() * 0.4f, cap.getY() + cap.getHeight() * 0.3f,
                                         light ? Colour(0xff9f9579) : Colour(0xff1d1d20), cap.getRight(), cap.getBottom(), true));
        g.fillEllipse(cap);
        g.setColour(light ? Colour(0xffb3261a) : amber);
        g.drawLine(Line<float>(c.getPointOnCircumference(d * 0.14f, ang), c.getPointOnCircumference(d * 0.42f, ang)), d * 0.07f);
    }

    void drawToggleButton(Graphics& g, ToggleButton& btn, bool, bool down) override
    {
        auto b = btn.getLocalBounds().toFloat().reduced(2.0f, 6.0f);
        const bool on = btn.getToggleState() || down;
        g.setColour(Colour(0xff6e6650)); g.fillRoundedRectangle(b.translated(0.0f, 3.0f), 5.0f);
        auto key = b.translated(0.0f, on ? 2.0f : 0.0f);
        g.setGradientFill(ColourGradient(Colour(0xffe5dcc3), 0.0f, key.getY(), Colour(0xffb7ad93), 0.0f, key.getBottom(), false));
        g.fillRoundedRectangle(key, 5.0f);
        g.setColour(Colours::white.withAlpha(0.5f)); g.drawLine(key.getX() + 4, key.getY() + 1, key.getRight() - 4, key.getY() + 1);
        g.setColour(Colour(0xff2a2a2a)); g.setFont(monoFont(10.0f));
        g.drawText(btn.getButtonText(), key.toNearestInt(), Justification::centred);
        const auto led = Rectangle<float>(7.0f, 7.0f).withCentre({ key.getRight() - 9.0f, key.getY() - 1.0f });
        if (btn.getToggleState()) { g.setColour(Colour(0x55ff3a1f)); g.fillEllipse(led.expanded(3.0f)); }
        g.setColour(btn.getToggleState() ? Colour(0xffff3a1f) : Colour(0xff4a1d14)); g.fillEllipse(led);
    }

    void drawButtonBackground(Graphics& g, Button& b, const Colour&, bool, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced(2.0f, 3.0f);
        g.setColour(Colours::black); g.fillRoundedRectangle(r.translated(0.0f, 3.0f), 5.0f);
        r = r.translated(0.0f, down ? 2.0f : 0.0f);
        g.setGradientFill(ColourGradient(Colour(0xff3a3a3a), 0.0f, r.getY(), Colour(0xff1f1f1f), 0.0f, r.getBottom(), false));
        g.fillRoundedRectangle(r, 5.0f);
        g.setColour(Colours::white.withAlpha(0.18f)); g.drawLine(r.getX() + 4, r.getY() + 1, r.getRight() - 4, r.getY() + 1);
    }
    void drawButtonText(Graphics& g, TextButton& b, bool, bool down) override
    {
        g.setColour(Colour(0xffe8dcc0)); g.setFont(monoFont(11.0f));
        g.drawText(b.getButtonText(), b.getLocalBounds().translated(0, down ? 2 : 0), Justification::centred);
    }
};

//==============================================================================
class Knob : public Component
{
public:
    std::function<void(String)> onTouch;

    Knob(StyrProcessor& p, const String& id, const String& name, bool light = false) : label(name)
    {
        s.setSliderStyle(Slider::RotaryVerticalDrag);
        s.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        s.setMouseDragSensitivity(220);
        s.getProperties().set("cream", light);
        addAndMakeVisible(s);
        att = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.apvts, id, s);
        auto* prm = p.apvts.getParameter(id);
        s.setDoubleClickReturnValue(true, prm->convertFrom0to1(prm->getDefaultValue()));
        s.onValueChange = [this] { repaint(); if (onTouch) onTouch(label + " " + pctText()); };
    }
    void resized() override { s.setBounds(getLocalBounds().withTrimmedBottom(28)); }
    void paint(Graphics& g) override
    {
        auto b = getLocalBounds();
        g.setFont(monoFont(10.0f)); g.setColour(cream);
        g.drawText(label, b.removeFromBottom(28).removeFromTop(14), Justification::centred);
        g.setColour(amber);
        g.drawText(pctText(), getLocalBounds().removeFromBottom(14), Justification::centred);
    }
private:
    String pctText() const { return String((int) std::round(s.getValue())) + "%"; }
    String label; Slider s; std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> att;
};

//==============================================================================
class DropZone : public Component, public FileDragAndDropTarget, private Timer
{
public:
    DropZone(StyrProcessor& p, int slotIndex) : proc(p), slot(slotIndex) { startTimerHz(8); }

    bool isInterestedInFileDrag(const StringArray& f) override { return f.size() > 0 && isAudio(File(f[0])); }
    void fileDragEnter(const StringArray&, int, int) override { over = true; repaint(); }
    void fileDragExit(const StringArray&) override { over = false; repaint(); }
    void filesDropped(const StringArray& f, int, int) override { over = false; proc.loadSample(slot, File(f[0])); refresh(); }
    void mouseUp(const MouseEvent& e) override
    {
        if (! e.mouseWasClicked()) return;
        chooser = std::make_unique<FileChooser>("Choose a one-shot", File(), "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");
        chooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles, [this](const FileChooser& c)
        { if (c.getResult().existsAsFile()) { proc.loadSample(slot, c.getResult()); refresh(); } });
    }
    void timerCallback() override { if (proc.getSample(slot).get() != shown.get()) refresh(); }

    void paint(Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        g.setColour(Colour(0xff0b0d0b)); g.fillRoundedRectangle(b, 7.0f);
        g.setColour(Colours::black.withAlpha(0.6f)); g.drawRoundedRectangle(b.reduced(0.5f), 7.0f, 1.5f);
        g.setColour(over ? ui::slotCol[0] : Colour(0xff5d6a5d));
        { Path p; p.addRoundedRectangle(b.reduced(2.0f), 6.0f); Path d; PathStrokeType(1.0f).createDashedStroke(d, p, std::array<float, 2> { 4.0f, 3.0f }.data(), 2); g.fillPath(d); }

        const auto wave = b.reduced(6.0f, 4.0f).withTrimmedBottom(14.0f);
        if (shown != nullptr)
        {
            g.setColour(slotCol[slot].withAlpha(0.15f)); g.fillRect(wave.getX(), wave.getCentreY() - 0.5f, wave.getWidth(), 1.0f);
            const auto& pk = shown->peaks; const float bw = wave.getWidth() / (float) pk.size();
            g.setColour(slotCol[slot].withAlpha(0.9f));
            for (size_t i = 0; i < pk.size(); ++i)
                g.fillRect(wave.getX() + (float) i * bw, wave.getCentreY() - pk[i] * wave.getHeight() * 0.5f, jmax(1.0f, bw * 0.8f), jmax(1.0f, pk[i] * wave.getHeight()));
        }
        g.setColour(Colour(0xff8fbf9a)); g.setFont(monoFont(10.0f));
        g.drawText(shown != nullptr ? shown->name.toUpperCase() : String("DROP ONE-SHOT HERE"), getLocalBounds().removeFromBottom(14).reduced(6, 0), shown != nullptr ? Justification::centredLeft : Justification::centred, true);
    }
    bool hasSample() const { return shown != nullptr; }
private:
    static bool isAudio(const File& f) { return f.hasFileExtension("wav;aif;aiff;flac;mp3;ogg"); }
    void refresh() { shown = proc.getSample(slot); repaint(); if (auto* p = getParentComponent()) p->repaint(); }
    StyrProcessor& proc; int slot; bool over = false; styr::SamplePtr shown; std::unique_ptr<FileChooser> chooser;
};

//==============================================================================
class CrtScreen : public Component, private Timer
{
public:
    explicit CrtScreen(StyrProcessor& p) : proc(p), insanity(p.apvts.getRawParameterValue("insanity"))
    {
        trace.fill(0.0f);
        startTimerHz(30);
    }
    void setOsd(const String& t) { osd = t; osdTicks = 75; }

    // heart-monitor trace: 3 new points per frame taken from the processor's scope ring, written left to right
    void timerCallback() override
    {
        const uint32_t w = proc.scopeW.load(std::memory_order_relaxed);
        for (int k = 2; k >= 0; --k)
        {
            const float v = proc.scope[(w - 1u - (uint32_t) (k * 170)) & 511u].load(std::memory_order_relaxed);
            trace[(size_t) head] = jlimit(-1.0f, 1.0f, v * 2.4f);
            head = (head + 1) % TR;
        }
        if (osdTicks > 0 && --osdTicks == 0) osd = {};
        repaint();
    }

    void paint(Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        Path clip; clip.addRoundedRectangle(b, 46.0f);
        g.saveState(); g.reduceClipRegion(clip, {});
        g.fillAll(Colour(0xff020402));

        const auto wb = b.reduced(b.getWidth() * 0.07f, 0.0f);
        const float wc = b.getCentreY(), amp = b.getHeight() * 0.3f;
        auto X = [&](int i) { return wb.getX() + wb.getWidth() * (float) i / (float) (TR - 1); };
        auto Y = [&](int i) { return wc - trace[(size_t) i] * amp; };
        constexpr int gap = 14, N = TR - gap, CH = 6;                    // small gap ahead of the head, like a hospital monitor
        const PathStrokeType::JointStyle js = PathStrokeType::curved;
        for (int j0 = 0; j0 < N - 1; j0 += CH)
        {
            const float al = std::pow((float) j0 / (float) N, 1.6f) * 0.95f + 0.05f;   // old samples fade out
            Path p; int prev = -1;
            for (int j = j0; j <= jmin(N - 1, j0 + CH); ++j)
            {
                const int i = (head + gap + j) % TR;
                if (prev < 0 || i < prev) p.startNewSubPath(X(i), Y(i)); else p.lineTo(X(i), Y(i));
                prev = i;
            }
            g.setColour(Colour(0xff55ff99).withAlpha(0.12f * al)); g.strokePath(p, PathStrokeType(8.0f, js, PathStrokeType::rounded));
            g.setColour(Colour(0xff55ff99).withAlpha(0.25f * al)); g.strokePath(p, PathStrokeType(4.0f, js, PathStrokeType::rounded));
            g.setColour(Colour(0xffb5ffd0).withAlpha(al));         g.strokePath(p, PathStrokeType(1.8f, js, PathStrokeType::rounded));
        }
        const int hi = (head - 1 + TR) % TR;                              // bright dot at the newest sample
        g.setColour(Colour(0x5955ff99)); g.fillEllipse(Rectangle<float>(14.0f, 14.0f).withCentre({ X(hi), Y(hi) }));
        g.setColour(Colour(0xffe8fff0)); g.fillEllipse(Rectangle<float>(5.2f, 5.2f).withCentre({ X(hi), Y(hi) }));

        if (osd.isNotEmpty())                                            // knob readouts, top left
        {
            g.setFont(monoFont(b.getHeight() * 0.05f));
            const auto t = b.reduced(b.getWidth() * 0.07f, b.getHeight() * 0.07f).withHeight(b.getHeight() * 0.07f).toNearestInt();
            g.setColour(Colour(0xff33ff99).withAlpha(0.25f)); g.drawText(osd, t.expanded(1), Justification::centredLeft);
            g.setColour(Colour(0xff7dffa6)); g.drawText(osd, t, Justification::centredLeft);
        }

        {                                                                // insanity readout, bottom right
            const String txt = "INSANITY " + String((int) std::round(insanity->load())) + "%";
            const auto r = Rectangle<float>(b.getX() + b.getWidth() * 0.07f, b.getHeight() * 0.91f, b.getWidth() * 0.86f, b.getHeight() * 0.09f).toNearestInt();
            g.setFont(monoFont(b.getHeight() * 0.031f));
            g.setColour(Colour(0xff33ff99).withAlpha(0.25f)); g.drawText(txt, r.expanded(1), Justification::centredRight);
            g.setColour(Colour(0xff7dffa6)); g.drawText(txt, r, Justification::centredRight);
        }

        g.setColour(Colours::black.withAlpha(0.26f));
        for (float y = 0.0f; y < b.getHeight(); y += 3.0f) g.fillRect(0.0f, y, b.getWidth(), 1.4f);
        ColourGradient vg(Colours::transparentBlack, b.getCentreX(), b.getCentreY(), Colour(0xd8000000), b.getX(), b.getY(), true);
        vg.addColour(0.55, Colours::transparentBlack);
        g.setGradientFill(vg); g.fillRect(b);
        g.restoreState();
    }
private:
    static constexpr int TR = 280;
    StyrProcessor& proc; std::atomic<float>* insanity;
    std::array<float, (size_t) TR> trace; int head = 0;
    String osd; int osdTicks = 0;
};

//==============================================================================
class ControllerPanel : public Component
{
public:
    ControllerPanel(StyrProcessor& p, int s, std::function<void(String)> touch) : slot(s), drop(p, s)
    {
        addAndMakeVisible(drop);
        static const char* mainIds[] = { "frag", "scatter", "morph", "smear", "pitch", "tone" };
        static const char* mainLbl[] = { "FRAG", "SCATTER", "MORPH", "SMEAR", "PITCH", "TONE" };
        static const char* gIds[]    = { "gsize", "grate", "gpos", "gspray" };
        static const char* gLbl[]    = { "G-SIZE", "G-RATE", "G-POS", "G-SPRAY" };
        static const char* bIds[]    = { "rev", "frz", "loop", "gon" };
        static const char* bLbl[]    = { "REV", "FREEZE", "LOOP", "GRAIN" };
        const String S = String::charToString("ABC"[s]);
        for (int i = 0; i < 6; ++i) add(p, slotId(s, mainIds[i]), mainLbl[i], S, touch);
        for (int i = 0; i < 4; ++i) add(p, slotId(s, gIds[i]), gLbl[i], S, touch);
        for (int i = 0; i < 4; ++i)
        {
            btn[i].setButtonText(bLbl[i]); addAndMakeVisible(btn[i]);
            att[i] = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(p.apvts, slotId(s, bIds[i]), btn[i]);
        }
    }
    void resized() override
    {
        drop.setBounds(14, 36, 272, 84);
        for (int i = 0; i < 6; ++i) knobs[(size_t) i]->setBounds(10 + (i % 3) * 93, 148 + (i / 3) * 84, 93, 84);
        for (int i = 0; i < 4; ++i) knobs[(size_t) (6 + i)]->setBounds(12 + i * 69, 346, 69, 84);
        for (int i = 0; i < 4; ++i) btn[i].setBounds(10 + i * 70, 440, 70, 34);
    }
    void paint(Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        g.setGradientFill(ColourGradient(Colour(0xff2e2e32), 0.0f, 0.0f, Colour(0xff26262a), 0.0f, b.getBottom(), false));
        g.fillRoundedRectangle(b, 12.0f);
        g.setColour(Colours::white.withAlpha(0.12f)); g.drawRoundedRectangle(b.reduced(0.5f), 12.0f, 1.0f);
        for (float x : { 12.0f, b.getRight() - 12.0f }) screw(g, x, 12.0f);
        g.setColour(cream); g.setFont(monoFont(12.0f));
        g.drawText("CONTROLLER " + String::charToString("ABC"[slot]), 28, 6, 200, 20, Justification::centredLeft);
        g.setColour(drop.hasSample() ? Colour(0xff3dff7a) : Colour(0xff1d3d27)); g.fillEllipse(b.getRight() - 40.0f, 10.0f, 10.0f, 10.0f);
        section(g, "FRAGMENT / MORPH", 126, 198);
        section(g, "GRANULIZER", 326, 108);
    }
    static void screw(Graphics& g, float x, float y)
    {
        g.setGradientFill(ColourGradient(Colour(0xffdddddd), x - 2, y - 2, Colour(0xff333333), x + 4, y + 4, true));
        g.fillEllipse(x - 4.5f, y - 4.5f, 9.0f, 9.0f);
    }
private:
    void add(StyrProcessor& p, const String& id, const String& lbl, const String& S, std::function<void(String)> touch)
    {
        auto k = std::make_unique<Knob>(p, id, lbl);
        k->onTouch = [S, touch](String t) { touch("SLOT " + S + " " + t); };
        addAndMakeVisible(*k); knobs.push_back(std::move(k));
    }
    void section(Graphics& g, const String& t, int y, int h)
    {
        g.setColour(Colour(0x33000000)); g.fillRoundedRectangle(8.0f, (float) y, 284.0f, (float) h, 8.0f);
        g.setColour(Colour(0xffc9a35b)); g.setFont(monoFont(10.0f)); g.drawText(t, 18, y + 4, 240, 14, Justification::centredLeft);
    }
    int slot; DropZone drop; std::vector<std::unique_ptr<Knob>> knobs; ToggleButton btn[4];
    std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> att[4];
};

//==============================================================================
class Rig : public Component
{
public:
    explicit Rig(StyrProcessor& p) : proc(p), crt(p)
    {
        auto touch = [this](String t) { crt.setOsd(t); };
        for (int s = 0; s < 3; ++s)
        {
            panels[s] = std::make_unique<ControllerPanel>(p, s, touch); addAndMakeVisible(*panels[s]);
            mix[s] = std::make_unique<Knob>(p, "mix_" + String::charToString("abc"[s]), "MIX " + String::charToString("ABC"[s]), true);
            mix[s]->onTouch = touch; addAndMakeVisible(*mix[s]);
        }
        insanity = std::make_unique<Knob>(p, "insanity", "INSANITY", true); insanity->onTouch = touch; addAndMakeVisible(*insanity);
        output = std::make_unique<Knob>(p, "output", "OUTPUT", false);      output->onTouch = touch;   addAndMakeVisible(*output);
        addAndMakeVisible(crt);
        const char* names[] = { "SAVE", "LOAD", "DICE", "INIT" };
        for (int i = 0; i < 4; ++i) { btns[i].setButtonText(names[i]); addAndMakeVisible(btns[i]); }
        btns[0].onClick = [this] { chooser = std::make_unique<FileChooser>("Save preset", File(), "*.styr");
            chooser->launchAsync(FileBrowserComponent::saveMode | FileBrowserComponent::canSelectFiles | FileBrowserComponent::warnAboutOverwriting,
                [this](const FileChooser& c) { if (c.getResult() != File()) { proc.savePresetFile(c.getResult().withFileExtension("styr")); crt.setOsd("PRESET SAVED"); } }); };
        btns[1].onClick = [this] { chooser = std::make_unique<FileChooser>("Load preset", File(), "*.styr");
            chooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
                [this](const FileChooser& c) { if (c.getResult().existsAsFile() && proc.loadPresetFile(c.getResult())) crt.setOsd("PRESET LOADED"); }); };
        btns[2].onClick = [this] { proc.randomise(); crt.setOsd("DICE ROLLED"); };
        btns[3].onClick = [this] { proc.initParams(); crt.setOsd("INIT"); };
    }

    void resized() override
    {
        crt.setBounds(62, 58, 560, 420);
        for (int i = 0; i < 3; ++i)
        {
            panels[i]->setBounds(36 + i * 312, 570, 300, 476);
            mix[i]->setBounds(676 + i * 92, 148, 90, 92);
        }
        output->setBounds(682, 262, 84, 92);
        insanity->setBounds(782, 252, 140, 116);
        for (int i = 0; i < 4; ++i) btns[i].setBounds(680 + (i % 2) * 134, 396 + (i / 2) * 44, 126, 40);
    }

    void paint(Graphics& g) override
    {
        const auto all = getLocalBounds().toFloat();
        g.setGradientFill(ColourGradient(Colour(0xff2a211a), all.getCentreX(), 0.0f, Colour(0xff0e0c0a), all.getCentreX(), all.getBottom(), false)); g.fillAll();

        // wooden TV cabinet
        const Rectangle<float> tv(20, 16, 960, 504);
        g.setGradientFill(ColourGradient(Colour(0xff8b6b45), tv.getX(), tv.getY(), Colour(0xff4a331c), tv.getRight(), tv.getBottom(), false));
        g.fillRoundedRectangle(tv, 26.0f);
        Random rnd(7); g.setColour(Colours::black.withAlpha(0.07f));
        for (int i = 0; i < 120; ++i) { const float y = 18.0f + rnd.nextFloat() * 500.0f; g.drawLine(24.0f, y, 976.0f, y + rnd.nextFloat() * 3.0f, 1.0f); }
        g.setColour(Colours::white.withAlpha(0.18f)); g.drawRoundedRectangle(tv.reduced(1.0f), 26.0f, 1.5f);

        // bezel around the glass
        const Rectangle<float> bez(44, 40, 596, 456);
        g.setColour(Colour(0xff111111)); g.fillRoundedRectangle(bez, 22.0f);
        g.setColour(Colours::white.withAlpha(0.12f)); g.drawRoundedRectangle(bez.reduced(0.5f), 22.0f, 1.0f);

        // side panel
        const Rectangle<float> side(660, 40, 300, 456);
        g.setGradientFill(ColourGradient(Colour(0xff2b2b2b), 0.0f, side.getY(), Colour(0xff1a1a1a), 0.0f, side.getBottom(), false));
        g.fillRoundedRectangle(side, 14.0f);

        nameplate(g, { 690, 54, 240, 78 });

        // deck
        const Rectangle<float> deck(20, 532, 960, 532);
        g.setGradientFill(ColourGradient(Colour(0xffd6ccb5), 0.0f, deck.getY(), Colour(0xffa39a84), 0.0f, deck.getBottom(), false));
        g.fillRoundedRectangle(deck, 18.0f);
        g.setColour(Colours::white.withAlpha(0.5f)); g.drawLine(40.0f, 534.0f, 960.0f, 534.0f, 2.0f);
        const Colour stripe[] = { Colour(0xffc9442a), Colour(0xffe88b2c), Colour(0xffe6c02f), Colour(0xff3f8f5a) };
        for (int i = 0; i < 4; ++i) { g.setColour(stripe[i]); g.fillRect(36.0f + (float) i * 232.0f, 556.0f, 232.0f, 5.0f); }
        g.setColour(Colour(0xff3dff7a)); g.fillEllipse(948.0f, 542.0f, 8.0f, 8.0f);
        ControllerPanel::screw(g, 32.0f, 544.0f);
        // cable from the console to the TV
        g.setGradientFill(ColourGradient(Colour(0xff111111), 480.0f, 0.0f, Colour(0xff333333), 500.0f, 0.0f, false));
        g.fillRoundedRectangle(483.0f, 512.0f, 34.0f, 28.0f, 6.0f);
    }

private:
    void nameplate(Graphics& g, Rectangle<float> r)
    {
        g.setColour(Colours::black.withAlpha(0.7f)); g.fillRoundedRectangle(r.translated(0.0f, 3.0f), 6.0f);
        ColourGradient mg(Colour(0xffeceef1), 0.0f, r.getY(), Colour(0xff8a8e95), 0.0f, r.getBottom(), false);
        mg.addColour(0.45, Colour(0xffa3a7ad)); mg.addColour(0.62, Colour(0xffd9dce0));
        g.setGradientFill(mg); g.fillRoundedRectangle(r, 6.0f);
        Random brush(3);                                                     // brushed-metal grain
        for (float x = r.getX() + 2.0f; x < r.getRight() - 2.0f; x += 2.0f) { g.setColour(Colours::black.withAlpha(brush.nextFloat() * 0.07f)); g.drawLine(x, r.getY() + 2.0f, x, r.getBottom() - 2.0f, 1.0f); }
        g.setColour(Colours::white.withAlpha(0.8f)); g.drawRoundedRectangle(r.reduced(1.0f), 6.0f, 1.0f);
        g.setColour(Colours::black.withAlpha(0.5f)); g.drawRoundedRectangle(r, 6.0f, 1.0f);
        ControllerPanel::screw(g, r.getX() + 12.0f, r.getCentreY()); ControllerPanel::screw(g, r.getRight() - 12.0f, r.getCentreY());
        g.setFont(serifFont(58.0f));                                         // engraved lowercase Times New Roman
        const auto t = r.toNearestInt();
        g.setColour(Colours::white.withAlpha(0.8f)); g.drawText("styr", t.translated(0, 1), Justification::centred);
        g.setColour(Colour(0xff565960));            g.drawText("styr", t, Justification::centred);
    }

    StyrProcessor& proc; CrtScreen crt;
    std::unique_ptr<ControllerPanel> panels[3]; std::unique_ptr<Knob> mix[3], insanity, output;
    TextButton btns[4]; std::unique_ptr<FileChooser> chooser;
};
} // namespace ui

//==============================================================================
class StyrEditor : public juce::AudioProcessorEditor
{
public:
    explicit StyrEditor(StyrProcessor&);
    ~StyrEditor() override;
    void resized() override;
private:
    ui::StyrLnF lnf;
    ui::Rig rig;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StyrEditor)
};
