#include <game/client/components/luckging/layout.h>

#include <gtest/gtest.h>

#include <initializer_list>
#include <utility>

TEST(LuckgingLayout, WelcomeFitsDifferentViewports)
{
	for(const auto &Size : {std::pair{320.0f, 180.0f}, std::pair{640.0f, 480.0f},
			std::pair{800.0f, 600.0f}, std::pair{1920.0f, 1080.0f}, std::pair{50.0f, 50.0f}})
	{
		const auto Layout = LuckgingBrand::StartLayout(Size.first, Size.second);
		const float Bottom = Layout.m_StartY + Layout.m_LogoHeight + Layout.m_LogoGap + 5.0f * Layout.m_ButtonHeight + 4.0f * Layout.m_ButtonGap;
		EXPECT_GE(Layout.m_StartY, 0.0f);
		EXPECT_LE(Layout.m_Width, Size.first);
		EXPECT_LE(Bottom, Size.second + 0.001f);
		EXPECT_GT(Layout.m_ButtonHeight, 0.0f);
	}
}

TEST(LuckgingLayout, EmptyViewportIsSafe)
{
	const auto Layout = LuckgingBrand::StartLayout(0.0f, 0.0f);
	EXPECT_EQ(Layout.m_Width, 0.0f);
	EXPECT_EQ(Layout.m_StartY, 0.0f);
}
