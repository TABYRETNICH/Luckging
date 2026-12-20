// Pure layout calculations for the Luckging welcome screen.
#ifndef GAME_CLIENT_COMPONENTS_LUCKGING_LAYOUT_H
#define GAME_CLIENT_COMPONENTS_LUCKGING_LAYOUT_H

#include <algorithm>

namespace LuckgingBrand
{
struct SStartLayout
{
	float m_Scale;
	float m_Width;
	float m_LogoHeight;
	float m_LogoGap;
	float m_ButtonHeight;
	float m_ButtonGap;
	float m_StartY;
};

inline SStartLayout StartLayout(float Width, float Height)
{
	Width = std::max(Width, 0.0f);
	Height = std::max(Height, 0.0f);
	const float Scale = std::clamp(std::min(Width / 720.0f, Height / 480.0f), 0.0f, 1.0f);
	const float LogoHeight = 108.0f * Scale;
	const float LogoGap = 18.0f * Scale;
	const float ButtonHeight = 40.0f * Scale;
	const float ButtonGap = 5.0f * Scale;
	const float TotalHeight = LogoHeight + LogoGap + 5.0f * ButtonHeight + 4.0f * ButtonGap;
	return {Scale, std::min(380.0f * Scale, Width * 0.72f), LogoHeight, LogoGap, ButtonHeight, ButtonGap,
		std::max(0.0f, (Height - TotalHeight) * 0.42f)};
}
} // namespace LuckgingBrand

#endif
