# DAORichPresence
A DAOLib Plugin to display the player's status in Dragon Age: Origins to Discord Rich Presence.

By default, the plugin keeps track of who the player character is (their name, class and level), where they are and what they are currently doing in the game, displaying it to Discord Rich Presence; changes are updated in near-real-time by listening to in-game events.

# Installation
Requires [DAOLib](https://github.com/Whocares66-Dev/DAOLib/tags) by Whocares66.<br>
Also requires the [latest supported x86 Microsoft Visual C++ Redistributable](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist).<br>
To install, place the richpresence.dll file into the installation folder […]Dragon Age\bin_ship\daolib\plugins\richpresence\. Place the included discord-rpc.dll into the Dragon Age\bin_ship folder.
To uninstall, remove the plugins\richpresence folder completely, and delete the discord-rpc.dll file.

Should support any of the official game versions from EA, GOG or Steam that are also supported by DAOLib itself, as wll as any RPC-enabled Discord client.

# Functionality
While a Discord Client and the game are both running simultaneously, assuming permissions for display of game status were given by the Discord user, the player's status appears in the Discord profile:
* The character name on one line
* The current activity beneath (Exploration (and where), conversation (and with whom), trade, menus, etc.)
* A changing large symbol (representing Heroic Achievements, with actual information available on mouseover)
* A small symbol (representing the player's class, with level details available on mouseover)

# Known limitations
* Technically English only; localization compliance is planned for a future release.
* Game Modules which skip character creation - such as Leliana's Song or The Darkspawn Chronicles, which have their own predetermined protagonists - may briefly display "Jaden" as a protagonist name and an unknown Class and Level. While some precautions were put in place for this, it may still occur; the name and class should be corrected on the next Area-Transition, however.

# Source
Available at https://github.com/shotgunBuckaneer/DAORichPresence
However, the submodule for DAOLib is not included. To obtain the source as it was seen during development, perform the following:

`git clone --recurse-submodules --branch v1.0.0 https://github.com/shotgunBuckaneer/DAORichPresence.git`

Also not included on this repository are the win32-dynamic files for Discord-RPC used in this development. Obtain them from: https://github.com/discord/discord-rpc

# Special Thanks
- Whocares66 for making DAOLib available
- Fozar for [Dragonborn Presence](https://github.com/Fozar/DragonbornPresence-SE), the original inspiration for this project

# Note
This utilizes the older discord-rpc.dll rather than the newer Discord SDK; this was a preference on my part as the already open-source tooling appeared easier to work with than having to first register for use of the SDK.
