// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=3d524bb49add218ca68e
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).

#pragma once

#include <nanovg.h>

#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace lunanx::ui
{

// Le pinceau du clavier de LunaONE (ui::PaintGameKeyboard), sur NanoVG, décalé en
// (x, y). Ses icônes sont des polygones et des traits ; ⇧, ⌫ et le curseur ▏, que
// les polices de l'app n'ont pas, restent tracés s'ils arrivent comme texte.
class KeyboardCanvas
{
  public:
    KeyboardCanvas(NVGcontext* vg, float x, float y, int font) : vg_(vg), x_(x), y_(y), font_(font) {}

    void RoundRect(float left, float top, float width, float height, float radius, std::uint32_t fill,
                   std::uint32_t stroke, float line)
    {
        nvgBeginPath(vg_);
        nvgRoundedRect(vg_, x_ + left, y_ + top, width, height, radius);
        if (fill >> 24)
        {
            nvgFillColor(vg_, Color(fill));
            nvgFill(vg_);
        }
        if ((stroke >> 24) && line > 0)
        {
            nvgStrokeWidth(vg_, line);
            nvgStrokeColor(vg_, Color(stroke));
            nvgStroke(vg_);
        }
    }

    // Corners as x, y pairs: the Shift and Backspace icons, those of the size and the opacity.
    void Polygon(const std::vector<float>& points, std::uint32_t fill, std::uint32_t stroke, float line)
    {
        if (points.size() < 4)
            return;
        nvgBeginPath(vg_);
        nvgMoveTo(vg_, x_ + points[0], y_ + points[1]);
        for (std::size_t i = 2; i + 1 < points.size(); i += 2)
            nvgLineTo(vg_, x_ + points[i], y_ + points[i + 1]);
        nvgClosePath(vg_);
        if (fill >> 24)
        {
            nvgFillColor(vg_, Color(fill));
            nvgFill(vg_);
        }
        if ((stroke >> 24) && line > 0)
        {
            nvgLineJoin(vg_, NVG_ROUND);
            nvgStrokeWidth(vg_, line);
            nvgStrokeColor(vg_, Color(stroke));
            nvgStroke(vg_);
        }
    }

    void Line(float x1, float y1, float x2, float y2, std::uint32_t color, float line)
    {
        if (!(color >> 24) || line <= 0)
            return;
        nvgBeginPath(vg_);
        nvgMoveTo(vg_, x_ + x1, y_ + y1);
        nvgLineTo(vg_, x_ + x2, y_ + y2);
        nvgLineCap(vg_, NVG_ROUND);
        nvgStrokeWidth(vg_, line);
        nvgStrokeColor(vg_, Color(color));
        nvgStroke(vg_);
    }

    float TextWidth(const std::string& text, float size)
    {
        if (text == kShift || text == kBackspace)
            return size * kIconScale;
        if (EndsWithCursor(text))
            return Width(text.substr(0, text.size() - kCursor.size()), size) + size * 0.25f;
        return Width(text, size);
    }

    void Text(const std::string& text, float cx, float cy, float size, std::uint32_t argb)
    {
        const NVGcolor color = Color(argb);
        if (text == kShift)
            return Shift(cx, cy, size, color);
        if (text == kBackspace)
            return Backspace(cx, cy, size, color);
        Font(size);
        nvgFillColor(vg_, color);
        if (!EndsWithCursor(text))
        {
            nvgTextAlign(vg_, NVG_ALIGN_CENTER | NVG_ALIGN_MIDDLE);
            nvgText(vg_, x_ + cx, y_ + cy, text.c_str(), nullptr);
            return;
        }
        const std::string shown = text.substr(0, text.size() - kCursor.size());
        const float left = x_ + cx - TextWidth(text, size) / 2;
        nvgTextAlign(vg_, NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
        nvgText(vg_, left, y_ + cy, shown.c_str(), nullptr);
        nvgBeginPath(vg_);
        nvgRect(vg_, left + Width(shown, size) + size * 0.08f, y_ + cy - size * 0.5f, std::max(1.5f, size * 0.07f),
                size);
        nvgFill(vg_);
    }

  private:
    static constexpr std::string_view kShift = "⇧", kBackspace = "⌫", kCursor = "▏";
    // Les icônes, à la taille des lettres voisines.
    static constexpr float kIconScale = 1.35f;

    static NVGcolor Color(std::uint32_t argb)
    {
        return nvgRGBA((argb >> 16) & 0xff, (argb >> 8) & 0xff, argb & 0xff, argb >> 24);
    }
    static bool EndsWithCursor(const std::string& text)
    {
        return text.size() >= kCursor.size() && std::string_view(text).substr(text.size() - kCursor.size()) == kCursor;
    }
    void Font(float size)
    {
        nvgFontFaceId(vg_, font_);
        nvgFontSize(vg_, size);
    }
    float Width(const std::string& text, float size)
    {
        if (text.empty())
            return 0;
        Font(size);
        return nvgTextBounds(vg_, 0, 0, text.c_str(), nullptr, nullptr);
    }
    // Une flèche creuse vers le haut.
    void Shift(float cx, float cy, float size, NVGcolor color)
    {
        const float s = size * kIconScale, x = x_ + cx, y = y_ + cy;
        nvgBeginPath(vg_);
        nvgMoveTo(vg_, x, y - 0.42f * s);
        nvgLineTo(vg_, x + 0.4f * s, y + 0.02f * s);
        nvgLineTo(vg_, x + 0.18f * s, y + 0.02f * s);
        nvgLineTo(vg_, x + 0.18f * s, y + 0.38f * s);
        nvgLineTo(vg_, x - 0.18f * s, y + 0.38f * s);
        nvgLineTo(vg_, x - 0.18f * s, y + 0.02f * s);
        nvgLineTo(vg_, x - 0.4f * s, y + 0.02f * s);
        nvgClosePath(vg_);
        nvgLineJoin(vg_, NVG_ROUND);
        nvgStrokeWidth(vg_, std::max(1.5f, s * 0.07f));
        nvgStrokeColor(vg_, color);
        nvgStroke(vg_);
    }
    // Une étiquette pointée vers la gauche, une croix dedans.
    void Backspace(float cx, float cy, float size, NVGcolor color)
    {
        const float s = size * kIconScale, x = x_ + cx, y = y_ + cy;
        nvgBeginPath(vg_);
        nvgMoveTo(vg_, x - 0.52f * s, y);
        nvgLineTo(vg_, x - 0.22f * s, y - 0.32f * s);
        nvgLineTo(vg_, x + 0.5f * s, y - 0.32f * s);
        nvgLineTo(vg_, x + 0.5f * s, y + 0.32f * s);
        nvgLineTo(vg_, x - 0.22f * s, y + 0.32f * s);
        nvgClosePath(vg_);
        const float c = x + 0.12f * s, arm = 0.13f * s;
        nvgMoveTo(vg_, c - arm, y - arm);
        nvgLineTo(vg_, c + arm, y + arm);
        nvgMoveTo(vg_, c + arm, y - arm);
        nvgLineTo(vg_, c - arm, y + arm);
        nvgLineJoin(vg_, NVG_ROUND);
        nvgLineCap(vg_, NVG_ROUND);
        nvgStrokeWidth(vg_, std::max(1.5f, s * 0.07f));
        nvgStrokeColor(vg_, color);
        nvgStroke(vg_);
    }

    NVGcontext* vg_;
    float x_, y_;
    int font_;
};

} // namespace lunanx::ui
