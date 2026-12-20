#include "Skin.h"
#include <BinaryData.h>

namespace ad6::ui
{
//==============================================================================
namespace
{
    juce::Typeface::Ptr face (const char* data, int size)
    {
        return juce::Typeface::createSystemTypefaceFor (data, (size_t) size);
    }
}

juce::Font panelFont (float height, bool bold)
{
    static juce::Typeface::Ptr b = face (Ad6Assets::texgyreheroscnbold_otf, Ad6Assets::texgyreheroscnbold_otfSize);
    static juce::Typeface::Ptr r = face (Ad6Assets::texgyreheroscnregular_otf, Ad6Assets::texgyreheroscnregular_otfSize);
    return juce::Font (juce::FontOptions (bold ? b : r).withHeight (height));
}

juce::Font headFont (float height)
{
    static juce::Typeface::Ptr t = face (Ad6Assets::texgyreherosbold_otf, Ad6Assets::texgyreherosbold_otfSize);
    return juce::Font (juce::FontOptions (t).withHeight (height)).withExtraKerningFactor (0.14f);
}

juce::Font brandFont (float height)
{
    static juce::Typeface::Ptr t = face (Ad6Assets::MichromaRegular_ttf, Ad6Assets::MichromaRegular_ttfSize);
    return juce::Font (juce::FontOptions (t).withHeight (height));
}

juce::Font monoFont (float height)
{
    static juce::Typeface::Ptr t = face (Ad6Assets::DejaVuSansMonoBold_ttf, Ad6Assets::DejaVuSansMonoBold_ttfSize);
    return juce::Font (juce::FontOptions (t).withHeight (height));
}

juce::Image logoMark()
{
    static juce::Image img = juce::ImageCache::getFromMemory (Ad6Assets::logo_mark_png, Ad6Assets::logo_mark_pngSize);
    return img;
}

void drawEngravedBox (juce::Graphics& g, juce::Rectangle<float> r, float alpha)
{
    // Försänkt fält: mörk överkant, ljus underkant.
    g.setColour (juce::Colours::black.withAlpha (0.45f * alpha));
    g.drawLine (r.getX(), r.getY(), r.getRight(), r.getY(), 1.2f);
    g.drawLine (r.getX(), r.getY(), r.getX(), r.getBottom(), 1.0f);
    g.setColour (juce::Colours::white.withAlpha (0.12f * alpha));
    g.drawLine (r.getX() + 1.0f, r.getBottom(), r.getRight(), r.getBottom(), 1.0f);
    g.drawLine (r.getRight(), r.getY() + 1.0f, r.getRight(), r.getBottom(), 1.0f);
}

void drawScrew (juce::Graphics& g, juce::Point<float> c, float radius, float slotAngle)
{
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillEllipse (c.x - radius - 0.5f, c.y - radius + 0.5f, radius * 2.0f + 1.0f, radius * 2.0f + 1.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffa9a498), c.x - radius, c.y - radius,
                                             juce::Colour (0xff57534b), c.x + radius, c.y + radius, false));
    g.fillEllipse (c.x - radius, c.y - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff3a3732));
    for (float a : { slotAngle, slotAngle + juce::MathConstants<float>::halfPi })
    {
        juce::Path slot;
        slot.addRectangle (-radius * 0.7f, -0.65f, radius * 1.4f, 1.3f);
        g.fillPath (slot, juce::AffineTransform::rotation (a).translated (c.x, c.y));
    }
}

void drawLamp (juce::Graphics& g, juce::Rectangle<float> r, juce::Colour lit, juce::Colour off, bool on, float alpha)
{
    const float d = std::min (r.getWidth(), r.getHeight());
    const auto e = r.withSizeKeepingCentre (d, d);
    g.setColour (juce::Colours::black.withAlpha (0.7f * alpha));
    g.fillEllipse (e.expanded (1.5f));
    g.setColour ((on ? lit : off).withAlpha (alpha));
    g.fillEllipse (e);
    if (on)
    {
        g.setColour (lit.brighter (0.2f).withAlpha (alpha));
        g.fillEllipse (e.reduced (d * 0.15f));
        g.setColour (juce::Colour (0xfffcd696).withAlpha (alpha));
        g.fillEllipse (e.getX() + d * 0.24f, e.getY() + d * 0.18f, d * 0.31f, d * 0.3f);
    }
    else
    {
        g.setColour (juce::Colours::white.withAlpha (0.09f * alpha));
        g.fillEllipse (e.getX() + d * 0.26f, e.getY() + d * 0.2f, d * 0.24f, d * 0.22f);
    }
}

void drawSectionFrame (juce::Graphics& g, juce::Rectangle<float> r, const juce::String& title, const juce::String& note)
{
    // Tryckt ram med rubriken centrerad i överkanten (som mdl4).
    const auto f = headFont (12.0f);
    const float tw = juce::GlyphArrangement::getStringWidth (f, title) + 16.0f;
    const float x0 = r.getX() + 2.0f, x1 = r.getRight() - 2.0f, y0 = r.getY() + 8.0f, y1 = r.getBottom() - 2.0f, rr = 5.0f;
    const float cx = r.getCentreX();
    juce::Path frame;
    frame.startNewSubPath (cx + tw * 0.5f, y0);
    frame.lineTo (x1 - rr, y0); frame.quadraticTo (x1, y0, x1, y0 + rr);
    frame.lineTo (x1, y1 - rr); frame.quadraticTo (x1, y1, x1 - rr, y1);
    frame.lineTo (x0 + rr, y1); frame.quadraticTo (x0, y1, x0, y1 - rr);
    frame.lineTo (x0, y0 + rr); frame.quadraticTo (x0, y0, x0 + rr, y0);
    frame.lineTo (cx - tw * 0.5f, y0);
    g.setColour (colours::hairline.withAlpha (0.6f));
    g.strokePath (frame, juce::PathStrokeType (1.0f));
    g.setFont (f);
    g.setColour (colours::text);
    g.drawText (title, juce::Rectangle<float> (cx - tw * 0.5f, y0 - 9.0f, tw, 18.0f), juce::Justification::centred, false);

    if (note.isNotEmpty())
    {
        // Notering (t.ex. röster i bruk) innanför ramen, uppe till höger under linjen.
        const auto nf = panelFont (9.5f).withExtraKerningFactor (0.06f);
        const float nw = juce::GlyphArrangement::getStringWidth (nf, note) + 4.0f;
        g.setFont (nf);
        g.setColour (colours::dispOn);
        g.drawText (note, juce::Rectangle<float> (x1 - 8.0f - nw, y0 + 4.0f, nw, 11.0f), juce::Justification::centredRight, false);
    }
}

float drawBrandHeader (juce::Graphics& g, juce::Rectangle<float> area, const juce::String& product, const juce::String& subtitle)
{
    // Produktnamnet i Michroma; undertiteln spärras till samma bredd, vänsterkanterna i liv.
    auto nameFont = brandFont (26.0f);
    auto subFont = panelFont (10.0f, false);
    const float nameW0 = juce::GlyphArrangement::getStringWidth (nameFont, product);
    const float subW0 = juce::GlyphArrangement::getStringWidth (subFont, subtitle);
    const float target = std::max (nameW0, subW0);
    nameFont = nameFont.withExtraKerningFactor ((target - nameW0) / (float) std::max (1, product.length() - 1) / nameFont.getHeight());
    subFont = subFont.withExtraKerningFactor ((target - subW0) / (float) std::max (1, subtitle.length() - 1) / subFont.getHeight());
    g.setColour (colours::text);
    g.setFont (nameFont);
    g.drawText (product, juce::Rectangle<float> (area.getX(), area.getY() - 1.0f, target + 40.0f, 28.0f), juce::Justification::centredLeft, false);
    g.setColour (colours::dimText);
    g.setFont (subFont);
    g.drawText (subtitle, juce::Rectangle<float> (area.getX(), area.getY() + 27.0f, target + 20.0f, 12.0f), juce::Justification::centredLeft, false);
    return target;
}

void drawLogo (juce::Graphics& g, juce::Point<float> topRight, float h)
{
    const auto img = logoMark();
    if (! img.isValid())
        return;
    const float w = h * (float) img.getWidth() / (float) img.getHeight();
    g.setOpacity (1.0f);
    g.drawImage (img, juce::Rectangle<float> (topRight.x - w, topRight.y, w, h), juce::RectanglePlacement::centred);
}

namespace
{
    float hashf (int x, int y)
    {
        uint32_t hsh = (uint32_t) x * 374761393u + (uint32_t) y * 668265263u;
        hsh = (hsh ^ (hsh >> 13)) * 1274126177u;
        return (float) ((hsh ^ (hsh >> 16)) & 0xffff) / 65535.0f;
    }
    float valueNoise (float x, float y)
    {
        const int xi = (int) std::floor (x), yi = (int) std::floor (y);
        const float fx = x - (float) xi, fy = y - (float) yi;
        const float sx = fx * fx * (3 - 2 * fx), sy = fy * fy * (3 - 2 * fy);
        const float a = hashf (xi, yi), b = hashf (xi + 1, yi), c = hashf (xi, yi + 1), d = hashf (xi + 1, yi + 1);
        return juce::jmap (sy, juce::jmap (sx, a, b), juce::jmap (sx, c, d));
    }
}

juce::Image makePanelTexture (int w, int h)
{
    // Askgrå, matt hammarlackerad plåt: fläckig ton i flera skalor, fint korn, mörkare åldrade kanter.
    juce::Image img (juce::Image::RGB, w, h, false);
    juce::Random rnd (606606);
    {
        juce::Image::BitmapData data (img, juce::Image::BitmapData::writeOnly);
        const auto base = colours::metal;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const float m = valueNoise ((float) x / 7.0f, (float) y / 7.0f) * 0.4f + valueNoise ((float) x / 26.0f, (float) y / 26.0f) * 0.35f
                              + valueNoise ((float) x / 90.0f + 40.0f, (float) y / 90.0f) * 0.25f;
                const float edge = std::min ({ (float) x, (float) (w - 1 - x), (float) y, (float) (h - 1 - y) });
                const float vig = edge < 40.0f ? (40.0f - edge) / 40.0f : 0.0f;
                const float n = (m - 0.5f) * 16.0f + (rnd.nextFloat() - 0.5f) * 5.0f - vig * vig * 14.0f;
                data.setPixelColour (x, y, juce::Colour::fromRGB ((juce::uint8) juce::jlimit (0, 255, (int) (base.getRed() + n * 0.96f)),
                                                                  (juce::uint8) juce::jlimit (0, 255, (int) (base.getGreen() + n)),
                                                                  (juce::uint8) juce::jlimit (0, 255, (int) (base.getBlue() + n))));
            }
    }
    juce::Graphics g (img);
    // smuts i hörn och nötta ljusare fläckar
    for (int i = 0; i < 26; ++i)
    {
        const float x = rnd.nextFloat() * (float) w, y = rnd.nextFloat() * (float) h, r = 20.0f + rnd.nextFloat() * 90.0f;
        const bool dark = rnd.nextFloat() < 0.6f;
        g.setGradientFill (juce::ColourGradient ((dark ? juce::Colour (0xff1e1b17) : juce::Colour (0xffb8b2a4)).withAlpha (0.10f), x, y,
                                                 juce::Colours::transparentBlack, x + r, y, true));
        g.fillEllipse (x - r, y - r * 0.7f, r * 2.0f, r * 1.4f);
    }
    // tunna repor
    for (int i = 0; i < 160; ++i)
    {
        const float x1 = rnd.nextFloat() * (float) w, y1 = rnd.nextFloat() * (float) h;
        const float len = 6.0f + rnd.nextFloat() * 50.0f, a = (rnd.nextFloat() - 0.5f) * 0.8f;
        g.setColour (juce::Colour (0xffe8e2d2).withAlpha (0.03f + rnd.nextFloat() * 0.05f));
        g.drawLine (x1, y1, x1 + std::cos (a) * len, y1 + std::sin (a) * len, 0.7f);
    }
    return img;
}

juce::Image makeGrimeOverlay (int w, int h)
{
    // Fint korn för ojämnt tryck (ritas svagt över allt).
    juce::Image img (juce::Image::ARGB, w, h, true);
    juce::Random rnd (4242);
    juce::Image::BitmapData data (img, juce::Image::BitmapData::readWrite);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
        {
            const float r = rnd.nextFloat();
            if (r < 0.06f)      data.setPixelColour (x, y, juce::Colour (0, 0, 0).withAlpha ((juce::uint8) (20 + rnd.nextInt (40))));
            else if (r > 0.99f) data.setPixelColour (x, y, juce::Colour (240, 235, 220).withAlpha ((juce::uint8) (10 + rnd.nextInt (20))));
        }
    return img;
}

//==============================================================================
LookAndFeel::LookAndFeel()
{
    setColour (juce::ComboBox::backgroundColourId, colours::dispGlass);
    setColour (juce::ComboBox::outlineColourId, juce::Colours::black);
    setColour (juce::ComboBox::textColourId, colours::dispOn);
    setColour (juce::ComboBox::arrowColourId, colours::dispOn);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff2a2724));
    setColour (juce::PopupMenu::textColourId, colours::keyText);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, colours::lampAmber);
    setColour (juce::PopupMenu::highlightedTextColourId, colours::blackPlastic);
    setColour (juce::PopupMenu::headerTextColourId, colours::lampAmber);
    setColour (juce::Label::textColourId, colours::text);
    setColour (juce::TextButton::buttonColourId, colours::blackPlastic);
    setColour (juce::TextButton::textColourOffId, colours::keyText);
    setColour (juce::TextButton::textColourOnId, colours::keyText);
    setColour (juce::Slider::textBoxBackgroundColourId, colours::dispGlass);
    setColour (juce::Slider::textBoxTextColourId, colours::dispOn);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::black);
    setColour (juce::BubbleComponent::backgroundColourId, juce::Colour (0xff2a2724));
    setColour (juce::BubbleComponent::outlineColourId, colours::keyText);
    setColour (juce::TooltipWindow::backgroundColourId, juce::Colour (0xff2a2724));
    setColour (juce::TooltipWindow::textColourId, colours::keyText);
    setColour (juce::TooltipWindow::outlineColourId, colours::keyText);
    setColour (juce::AlertWindow::backgroundColourId, colours::metal);
    setColour (juce::AlertWindow::textColourId, colours::text);
    setColour (juce::TextEditor::backgroundColourId, colours::dispGlass);
    setColour (juce::TextEditor::textColourId, colours::dispOn);
    setColour (juce::TextEditor::outlineColourId, juce::Colours::black);
}

juce::Typeface::Ptr LookAndFeel::getTypefaceForFont (const juce::Font& f)
{
    return panelFont (f.getHeight(), f.isBold()).getTypefacePtr();
}

void LookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float pos,
                                    float startAngle, float endAngle, juce::Slider& slider)
{
    // Svart visarratt som mdl4: tryckta skalstreck, rund bas med upphöjd vinge och vit visarlinje.
    const auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height);
    const float R = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto c = bounds.getCentre();
    const float a = startAngle + pos * (endAngle - startAngle);

    const bool bipolar = slider.getMinimum() < 0.0 && juce::approximatelyEqual (slider.getMinimum(), -slider.getMaximum());
    g.setColour (colours::dimText.withAlpha (0.85f));
    for (int i = 0; i <= 10; ++i)
    {
        const float m = startAngle + (endAngle - startAngle) * (float) i / 10.0f;
        const bool major = i == 0 || i == 10 || (bipolar && i == 5);
        const auto p0 = c.getPointOnCircumference (R * (major ? 0.84f : 0.88f), m), p1 = c.getPointOnCircumference (R * 0.99f, m);
        g.drawLine ({ p0, p1 }, major ? 1.4f : 1.0f);
    }

    const auto baseCol = colours::knobBody, finCol = juce::Colour (0xff38332d);
    const float rb = R * 0.68f, wall = R * 0.09f, fwall = R * 0.08f;
    juce::Path base;
    base.addEllipse (c.x - rb, c.y - rb, rb * 2, rb * 2);
    juce::DropShadow (juce::Colours::black.withAlpha (0.7f), juce::roundToInt (R * 0.16f), { 0, juce::roundToInt (R * 0.12f) }).drawForPath (g, base);
    g.setColour (baseCol.darker (1.2f));
    g.fillEllipse (c.x - rb, c.y - rb + wall, rb * 2, rb * 2);
    g.fillRect (c.x - rb, c.y, rb * 2, wall);
    g.setGradientFill (juce::ColourGradient (baseCol.brighter (0.15f), c.x - rb * 0.4f, c.y - rb * 0.6f, baseCol.darker (0.25f), c.x + rb * 0.5f, c.y + rb, true));
    g.fillPath (base);
    juce::Path rim;
    rim.addCentredArc (c.x, c.y, rb - 0.8f, rb - 0.8f, 0.0f, -2.1f, -0.3f, true);
    g.setColour (juce::Colours::white.withAlpha (0.12f));
    g.strokePath (rim, juce::PathStrokeType (1.0f));

    const float L0 = rb * 0.96f, L1 = rb * 0.82f, wf = rb * 0.12f, wb = rb * 0.27f;
    juce::Path fin;
    fin.startNewSubPath (-wf, -L0); fin.lineTo (wf, -L0); fin.lineTo (wb, L1 * 0.7f);
    fin.lineTo (wb * 0.75f, L1); fin.lineTo (-wb * 0.75f, L1); fin.lineTo (-wb, L1 * 0.7f); fin.closeSubPath();
    const auto xf = juce::AffineTransform::rotation (a).translated (c);
    g.setColour (finCol.darker (1.0f));
    for (float dy = 1.0f; dy <= fwall; dy += 1.0f) g.fillPath (fin, xf.translated (0, dy));
    g.setColour (finCol);
    g.fillPath (fin, xf);
    const auto p0 = c.getPointOnCircumference (rb * 0.15f, a), p1 = c.getPointOnCircumference (L0 * 0.98f, a);
    g.setColour (juce::Colour (0xffe6dfcc));
    g.drawLine ({ p0, p1 }, std::max (1.4f, R * 0.09f));
    g.drawLine (p1.x, p1.y, p1.x, p1.y + fwall, std::max (1.4f, R * 0.07f));
}

void LookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool, int, int, int, int, juce::ComboBox&)
{
    // Väljare = liten försänkt bärnstensdisplay.
    const auto r = juce::Rectangle<float> (0.0f, 0.0f, (float) width, (float) height).reduced (1.5f);
    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.fillRoundedRectangle (r.expanded (1.5f), 2.5f);
    g.setColour (colours::dispGlass);
    g.fillRect (r);
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRect (r.withHeight (2.0f));
    if (width >= 56)   // smala väljare: ingen pil, så att texten får plats
    {
        juce::Path arrow;
        const float ax = (float) width - 10.0f, ay = (float) height * 0.5f;
        arrow.addTriangle (ax - 3.5f, ay - 2.0f, ax + 3.5f, ay - 2.0f, ax, ay + 3.0f);
        g.setColour (colours::dispOn.withAlpha (0.8f));
        g.fillPath (arrow);
    }
}

void LookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    const bool narrow = box.getWidth() < 56;
    label.setBounds (narrow ? 2 : 5, 1, box.getWidth() - (narrow ? 4 : 19), box.getHeight() - 2);
    label.setJustificationType (narrow ? juce::Justification::centred : juce::Justification::centredLeft);
    label.setFont (getComboBoxFont (box));
    label.setColour (juce::Label::textColourId, colours::dispOn);
}

juce::Font LookAndFeel::getComboBoxFont (juce::ComboBox& box)
{
    return monoFont (std::min (box.getWidth() < 56 ? 10.5f : 12.0f, (float) box.getHeight() * 0.5f));
}

juce::Font LookAndFeel::getPopupMenuFont()
{
    return panelFont (15.0f, false);
}

juce::Font LookAndFeel::getTextButtonFont (juce::TextButton&, int buttonHeight)
{
    return panelFont (std::min (12.5f, (float) buttonHeight * 0.5f)).withExtraKerningFactor (0.06f);
}

void LookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool highlighted, bool down)
{
    // Tryckknapp som mdl4: hål i plåten, svart knapp. Uppe = ljusare yta med ljus överkant; nedtryckt = försänkt.
    const auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool pressed = down || (b.getClickingTogglesState() && b.getToggleState());
    g.setColour (juce::Colours::black.withAlpha (0.75f));
    g.fillRoundedRectangle (r, 2.0f);
    if (pressed)
    {
        const auto face = r.reduced (2.5f).withTrimmedTop (1.0f);
        g.setColour (colours::blackPlastic.darker (0.2f));
        g.fillRoundedRectangle (face, 1.5f);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRect (face.withHeight (2.0f));
    }
    else
    {
        const auto face = r.reduced (1.3f).withTrimmedBottom (1.8f);
        g.setColour (colours::blackPlastic.darker (0.4f));
        g.fillRoundedRectangle (face.translated (0.0f, 1.4f), 1.5f);
        g.setColour (juce::Colour (0xff38332d).brighter (highlighted ? 0.25f : 0.12f));
        g.fillRoundedRectangle (face, 1.5f);
        g.setColour (juce::Colours::white.withAlpha (0.16f));
        g.fillRect (face.reduced (2.0f, 0.0f).withHeight (1.0f).translated (0.0f, 1.0f));
    }

    // Växlingsknappar har en LED till vänster. "active" = något pågår (t.ex. sekvensern spelar).
    if (b.getClickingTogglesState())
    {
        const bool lit = b.getToggleState() || (bool) b.getProperties().getWithDefault ("active", false);
        const float d = std::min (8.0f, r.getHeight() - 10.0f);
        drawLamp (g, juce::Rectangle<float> (r.getX() + 8.0f, r.getCentreY() - d * 0.5f + (pressed ? 0.5f : 0.0f), d, d),
                  colours::lampRed, colours::lampRedOff, lit);
    }
}

void LookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool down)
{
    auto r = b.getLocalBounds().reduced (4, 0);
    const bool pressed = down || (b.getClickingTogglesState() && b.getToggleState());
    if (b.getClickingTogglesState())
        r.removeFromLeft (14);   // plats för LED:en
    g.setFont (getTextButtonFont (b, b.getHeight()));
    g.setColour (colours::keyText.withAlpha (b.isEnabled() ? (pressed ? 1.0f : 0.85f) : 0.4f));
    g.drawFittedText (b.getButtonText().toUpperCase(), r.translated (0, pressed ? 1 : 0), juce::Justification::centred, 1);
}

juce::Label* LookAndFeel::createSliderTextBox (juce::Slider& slider)
{
    // Sifferrutor (Pulses, From/To …): liten bärnstensdisplay.
    auto* l = LookAndFeel_V4::createSliderTextBox (slider);
    l->setColour (juce::Label::backgroundColourId, colours::dispGlass);
    l->setColour (juce::Label::textColourId, colours::dispOn);
    l->setColour (juce::Label::outlineColourId, juce::Colours::black);
    l->setColour (juce::TextEditor::backgroundColourId, colours::dispGlass);
    l->setColour (juce::TextEditor::textColourId, colours::dispOn);
    l->setColour (juce::TextEditor::highlightColourId, colours::lampAmber.withAlpha (0.4f));
    l->setFont (monoFont (12.0f));
    return l;
}

void LookAndFeel::drawLabel (juce::Graphics& g, juce::Label& label)
{
    if (dynamic_cast<juce::Slider*> (label.getParentComponent()) != nullptr)
    {
        const auto r = label.getLocalBounds().toFloat().reduced (1.0f);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.fillRoundedRectangle (r.expanded (1.0f), 2.0f);
        g.setColour (colours::dispGlass);
        g.fillRect (r);
        if (! label.isBeingEdited())
        {
            g.setColour (colours::dispOn.withAlpha (label.isEnabled() ? 1.0f : 0.4f));
            g.setFont (monoFont (12.0f));
            g.drawFittedText (label.getText(), label.getLocalBounds().reduced (2, 0), juce::Justification::centred, 1);
        }
        return;
    }
    LookAndFeel_V4::drawLabel (g, label);
}

void LookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int width, int height)
{
    g.fillAll (juce::Colour (0xff2a2724));
    g.setColour (colours::keyText.withAlpha (0.5f));
    g.drawRect (0, 0, width, height, 1);
}

//==============================================================================
Control::Control (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramId, const juce::String& text,
                  juce::Colour colour, bool isChoice)
{
    label.setText (text.toUpperCase(), juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (panelFont (11.0f).withExtraKerningFactor (0.06f));
    label.setColour (juce::Label::textColourId, colours::dimText);
    label.setInterceptsMouseClicks (false, false);
    addAndMakeVisible (label);

    auto* param = apvts.getParameter (paramId);
    jassert (param != nullptr);

    if (isChoice)
    {
        combo = std::make_unique<juce::ComboBox>();
        if (auto* choice = dynamic_cast<juce::AudioParameterChoice*> (param))
            combo->addItemList (choice->choices, 1);
        else if (dynamic_cast<juce::AudioParameterBool*> (param) != nullptr)
            combo->addItemList ({ "Off", "On" }, 1);
        comboAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (apvts, paramId, *combo);
        combo->setTooltip (param->getName (64));
        addAndMakeVisible (*combo);
    }
    else
    {
        slider = std::make_unique<juce::Slider> (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox);
        slider->setName (paramId);
        slider->setColour (juce::Slider::rotarySliderFillColourId, colour);
        slider->setPopupDisplayEnabled (true, true, nullptr, 1500);
        slider->setMouseDragSensitivity (220);
        sliderAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, paramId, *slider);
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (param))
            slider->setDoubleClickReturnValue (true, ranged->convertFrom0to1 (ranged->getDefaultValue()));
        slider->setTooltip (param->getName (64) + " (double-click = default)");
        addAndMakeVisible (*slider);
    }
}

void Control::resized()
{
    auto r = getLocalBounds();
    auto labelArea = r.removeFromBottom (17);
    label.setBounds (labelArea);

    if (slider != nullptr)
    {
        const int size = std::min (r.getWidth(), r.getHeight());
        slider->setBounds (r.withSizeKeepingCentre (size, size));
    }
    else if (combo != nullptr)
    {
        combo->setBounds (r.withSizeKeepingCentre (std::min (r.getWidth() - 4, 104), 24));
    }
}

//==============================================================================
Section::Section (const char* t, juce::Colour c) : title (juce::String::fromUTF8 (t)), colour (c) {}

void Section::add (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramId, const juce::String& label,
                   bool isChoice)
{
    controls.push_back (std::make_unique<Control> (apvts, paramId, label, colour, isChoice));
    addAndMakeVisible (*controls.back());
}

void Section::paint (juce::Graphics& g)
{
    drawSectionFrame (g, getLocalBounds().toFloat().reduced (3.0f), title, note);

    // Grupp (undertonen): tunn ram runt rattarna och en liten rubrik i ramens överkant.
    if (groupFirst >= 0 && groupFirst < (int) controls.size())
    {
        auto box = controls[(size_t) groupFirst]->getBounds().getUnion (controls.back()->getBounds()).toFloat()
                       .expanded (2.0f, 0.0f).withTrimmedTop (-3.0f).withTrimmedBottom (-1.0f);
        g.setColour (juce::Colours::black.withAlpha (0.10f));
        g.fillRoundedRectangle (box, 3.0f);
        g.setColour (colours::hairline.withAlpha (0.4f));
        g.drawRoundedRectangle (box, 3.0f, 0.8f);

        const auto f = panelFont (9.0f).withExtraKerningFactor (0.08f);
        const float tw = juce::GlyphArrangement::getStringWidth (f, groupCaption) + 8.0f;
        auto cap = juce::Rectangle<float> (box.getCentreX() - tw * 0.5f, box.getY() - 5.0f, tw, 10.0f);
        g.setColour (colours::metal);
        g.fillRect (cap);
        g.setFont (f);
        g.setColour (colours::dimText);
        g.drawText (groupCaption, cap, juce::Justification::centred);
    }
}

void Section::resized()
{
    auto r = getLocalBounds().reduced (8, 6);
    r.removeFromTop (22);
    if (groupFirst >= 0)
        r.removeFromTop (9);   // plats för gruppens rubrik under sektionsrubriken
    if (controls.empty())
        return;

    const int w = r.getWidth() / (int) controls.size();
    for (auto& c : controls)
        c->setBounds (r.removeFromLeft (w));
}
} // namespace ad6::ui
