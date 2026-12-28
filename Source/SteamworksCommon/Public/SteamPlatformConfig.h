// Copyright PoFig Games Studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Misc/App.h"
#include "Misc/EngineVersion.h"
#include "Online/OnlineMeta.h"


namespace PoFigGames::Steam
{
	/**
	 * @enum ESteamTransport
	 *
	 * @brief Which of the two current Steam networking APIs carries the game traffic.
	 *
	 * Both relay through the same Steam Datagram Relay and both offer reliable and unreliable delivery;
	 * they differ in what the game has to do about connections. Valve recommends the connection oriented
	 * one for anything which wants to know why a peer went away, and the connectionless one for code
	 * written against UDP which only wants to send to an identity.
	 */
	enum class ESteamTransport : uint8
	{
		/**
		 * ISteamNetworkingSockets: listen sockets, connections and poll groups, with a reason reported
		 * for every connection which fails or closes.
		 */
		Sockets,

		/**
		 * ISteamNetworkingMessages: no listen socket and no connection handle, messages are addressed to
		 * an identity on a channel and sessions are established implicitly.
		 */
		Messages
	};

	STEAMWORKSCOMMON_API const TCHAR* LexToString(ESteamTransport Transport);
	STEAMWORKSCOMMON_API void LexFromString(ESteamTransport& OutTransport, const TCHAR* InString);

	/**
	 * @struct FSteamPlatformConfig
	 *
	 * @brief Settings the Steamworks APIs are brought up with, loaded from the [OnlineServices.Steam] section.
	 */
	struct FSteamPlatformConfig
	{
		/** Whether Steam carries the game traffic at all; without it the engine stays on its own sockets. */
		bool bUseSteamTransport { true };

		/** Whether Steam becomes the socket subsystem the engine reaches for by default. */
		bool bOverrideDefaultSubsystem { true };

		/**
		 * Peers connect to one another without either of them being the one who listens.
		 *
		 * Valve offers this as the answer for connecting two players without assigning the roles of client
		 * and server, in place of the connectionless transport. It applies to ESteamTransport::Sockets;
		 * the connectionless transport has no roles to begin with.
		 */
		bool bUseSymmetricConnect { false };

		/** Which Steam networking API carries the traffic. */
		ESteamTransport Transport { ESteamTransport::Sockets };

		/**
		 * Whether a client also brings the game server API up.
		 *
		 * Not needed to host over the relay, where a listen server listens on the player's own identity. A
		 * dedicated server always runs the game server API and never reads this.
		 */
		bool bInitServerOnClient { false };

		/**
		 * Whether a game started outside of Steam relaunches itself through the client.
		 *
		 * Steam only talks to a process it started, or to one with steam_appid.txt beside it. A development
		 * build writes that file itself, so this does nothing there; a Test or Shipping build run from a
		 * folder has no API at all unless it is restarted through Steam. On for a build which is published.
		 */
		bool bRelaunchInSteam { false };

		/**
		 * Whether Steam traffic goes through the Datagram Relay rather than straight to an address.
		 *
		 * One answer for the whole process, host and client alike: a build where this is on is reached by
		 * Steam identity, and a build where it is off is reached by address. Neither can be guessed from
		 * the machine a process happens to run on, and the two sides of a match have to agree.
		 */
		bool bUseRelay { true };

		/** Whether the game server announces itself as VAC secured; clients see this in the server browser. */
		bool bVACEnabled { true };

		/**
		 * Whether the game server sends heartbeats to the Steam master server, which is what puts it in the
		 * server browser and in server list queries.
		 *
		 * A game where a match is found through a lobby rather than through a server list has no use for
		 * that, and a server which is not listed is also not probed by everybody who is browsing.
		 */
		bool bAdvertiseServer { true };

		/**
		 * Name the server browser shows for this server. The command line wins over it, as -ServerName=,
		 * and an empty value leaves the name to whoever reports the match, falling back to ProductName.
		 */
		FString ServerName { };

		/**
		 * Port the Steam master server queries the game server on, for the server browser and the
		 * server list of the game.
		 */
		uint32 GameServerQueryPort { 27015 };

		/**
		 * Steam application id the APIs are initialized for.
		 *
		 * It has to be the id of the app the running build belongs to; Steam refuses to initialize for
		 * anything else, and a development build reads it from steam_appid.txt next to the executable.
		 */
		uint32 SteamAppId { 0 };

		/** Name the game server reports to the Steam master server; defaults to the name of the project. */
		FString ProductName { FApp::GetProjectName() };

		/** Folder name the game server reports, which is how Steam tells one game's servers from another's. */
		FString GameDirectory { TEXT("Server") };

		/**
		 * Version the game server reports.
		 *
		 * The master server lists only the servers of the latest version (steam_gameserver.h, checked on
		 * 2026-12-28), so it has to change whenever a build stops being compatible with the previous one.
		 */
		FString GameVersion { FEngineVersion::Current().ToString(EVersionComponent::Changelist) };

		/** Free text the server browser shows next to the server. */
		FString GameDescription { TEXT("Game Description") };
	};

	/**
	 * The settings in [OnlineServices] and [OnlineServices.Steam], read the way the default online services instance
	 * reads them outside the editor.
	 */
	STEAMWORKSCOMMON_API FSteamPlatformConfig LoadSteamPlatformConfig();
}


namespace UE::Online::Meta
{
	BEGIN_ONLINE_STRUCT_META(PoFigGames::Steam::FSteamPlatformConfig)
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bUseSteamTransport),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bOverrideDefaultSubsystem),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bUseSymmetricConnect),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, Transport),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bRelaunchInSteam),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bInitServerOnClient),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bUseRelay),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bVACEnabled),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, bAdvertiseServer),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, ServerName),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, GameServerQueryPort),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, SteamAppId),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, ProductName),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, GameDirectory),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, GameVersion),
		ONLINE_STRUCT_FIELD(PoFigGames::Steam::FSteamPlatformConfig, GameDescription)
	END_ONLINE_STRUCT_META()
}
