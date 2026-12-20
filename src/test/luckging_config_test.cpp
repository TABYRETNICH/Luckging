#include "test.h"

#include <base/io.h>
#include <engine/config.h>
#include <engine/console.h>
#include <engine/kernel.h>
#include <engine/shared/config.h>
#include <engine/storage.h>

#include <gtest/gtest.h>

#include <memory>

namespace
{
struct CConfigRestore
{
	CConfig m_Backup = g_Config;
	~CConfigRestore() { g_Config = m_Backup; }
};

struct CConfigSession
{
	std::unique_ptr<IKernel> m_pKernel{IKernel::Create()};
	IConsole *m_pConsole;
	IConfigManager *m_pConfig;

	explicit CConfigSession(IStorage *pStorage)
	{
		m_pKernel->RegisterInterface(pStorage, false);
		m_pConsole = CreateConsole(CFGFLAG_CLIENT).release();
		m_pKernel->RegisterInterface(m_pConsole);
		m_pConfig = CreateConfigManager();
		m_pKernel->RegisterInterface(m_pConfig);
		m_pConsole->Init();
		m_pConfig->Init();
	}
};
}

TEST(LuckgingConfig, LegacySettingsAndSaveReload)
{
	CConfigRestore Restore;
	CTestInfo Info;
	Info.m_DeleteTestStorageFilesOnSuccess = true;
	auto pStorage = Info.CreateTestStorage();
	ASSERT_NE(pStorage, nullptr);
	ASSERT_TRUE(pStorage->CreateFolder("BestClient", IStorage::TYPE_SAVE));
	IOHANDLE File = pStorage->OpenFile("settings_BestClient.cfg", IOFLAG_WRITE, IStorage::TYPE_SAVE);
	ASSERT_NE(File, nullptr);
	const char Legacy[] = "bc_animations 0\nbc_main_menu_animation 0\nbc_seasonal_decorations 0\n";
	ASSERT_EQ(io_write(File, Legacy, sizeof(Legacy) - 1), sizeof(Legacy) - 1);
	ASSERT_EQ(io_close(File), 0);

	unsigned Accent;
	{
		CConfigSession Session(pStorage.get());
		ASSERT_TRUE(Session.m_pConsole->ExecuteFile("settings_BestClient.cfg", IConsole::CLIENT_ID_UNSPECIFIED));
		EXPECT_EQ(g_Config.m_BcAnimations, 0);
		EXPECT_EQ(g_Config.m_BcMainMenuAnimation, 0);
		EXPECT_EQ(g_Config.m_BcSeasonalDecorations, 0);
		EXPECT_EQ(g_Config.m_LuckAccentColor, DefaultConfig::LuckAccentColor);
		Session.m_pConsole->ExecuteLine("luck_accent_color 1234567", IConsole::CLIENT_ID_UNSPECIFIED);
		Accent = g_Config.m_LuckAccentColor;
		EXPECT_NE(Accent, DefaultConfig::LuckAccentColor);
		Session.m_pConsole->ExecuteLine("ui_settings_page 16", IConsole::CLIENT_ID_UNSPECIFIED);
		ASSERT_TRUE(Session.m_pConfig->Save());
	}
	{
		CConfigSession Session(pStorage.get());
		ASSERT_TRUE(Session.m_pConsole->ExecuteFile("settings_ddnet.cfg", IConsole::CLIENT_ID_UNSPECIFIED));
		ASSERT_TRUE(Session.m_pConsole->ExecuteFile("settings_BestClient.cfg", IConsole::CLIENT_ID_UNSPECIFIED));
		EXPECT_EQ(g_Config.m_LuckAccentColor, Accent);
		EXPECT_EQ(g_Config.m_BcAnimations, 0);
		EXPECT_EQ(g_Config.m_BcMainMenuAnimation, 0);
		EXPECT_EQ(g_Config.m_BcSeasonalDecorations, 0);
		EXPECT_EQ(g_Config.m_UiSettingsPage, 16);
	}
}
