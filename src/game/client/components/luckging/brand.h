// Luckging's original clover, drawn as scalable geometry by the client renderer.
#ifndef GAME_CLIENT_COMPONENTS_LUCKGING_BRAND_H
#define GAME_CLIENT_COMPONENTS_LUCKGING_BRAND_H

#include <base/color.h>
#include <engine/graphics.h>
#include <engine/shared/config.h>
#include <game/client/ui_rect.h>

#include <algorithm>
#include <initializer_list>

namespace LuckgingBrand
{
inline ColorRGBA Accent()
{
	return color_cast<ColorRGBA>(ColorHSLA(g_Config.m_LuckAccentColor));
}

// Four paired round leaves and a stem; no texture resolution or external asset required.
inline void DrawClover(IGraphics *pGraphics, const CUIRect &Rect, ColorRGBA Color)
{
	const float Size = std::min(Rect.w, Rect.h);
	const float X = Rect.x + Rect.w * 0.5f;
	const float Y = Rect.y + Rect.h * 0.45f;
	pGraphics->TextureClear();
	pGraphics->QuadsBegin();
	pGraphics->SetColor(Color);
	IGraphics::CFreeformItem Stem(X - Size * 0.025f, Y + Size * 0.08f, X + Size * 0.025f, Y + Size * 0.08f,
		X + Size * 0.13f, Y + Size * 0.47f, X + Size * 0.065f, Y + Size * 0.47f);
	pGraphics->QuadsDrawFreeform(&Stem, 1);
	for(int SideX : {-1, 1})
		for(int SideY : {-1, 1})
		{
			pGraphics->DrawCircle(X + SideX * Size * 0.17f, Y + SideY * Size * 0.11f, Size * 0.14f, 24);
			pGraphics->DrawCircle(X + SideX * Size * 0.11f, Y + SideY * Size * 0.17f, Size * 0.14f, 24);
		}
	pGraphics->DrawCircle(X, Y, Size * 0.09f, 24);
	pGraphics->QuadsEnd();
}
} // namespace LuckgingBrand

#endif
