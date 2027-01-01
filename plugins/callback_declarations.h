/*
===========================================================================
    Copyright (C) 2010-2013  Ninja and TheKelm

    This file is part of CoD4X Plugin Handler source code.

    CoD4X Plugin Handler source code is free software: you can redistribute it and/or modify
    it under the terms of the GNU Affero General Public License as
    published by the Free Software Foundation, either version 3 of the
    License, or (at your option) any later version.

    CoD4X Plugin Handler source code is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Affero General Public License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>
===========================================================================
*/


#ifndef PLUGIN_INCLUDES

    #error Please include pinc.h instead!

#endif /*PLUGIN_INCLUDES*/

    // ----------------------------------------------------------------------------//
    // Callbacks available for use in plugin API, sorted alphabetically by module. //
    // ----------------------------------------------------------------------------//

	PCL void OnInfoRequest(pluginInfo_t *info);
	PCL int OnInit();
	PCL void OnMessageSent(char* message, int slot, qboolean *show, int mode);
	// ANVIL: before one chat line from slot goes to recipient_slot. Setting show to qfalse keeps it from them.
	PCL void OnMessageSentTo(int slot, int recipient_slot, qboolean *show);
	// ANVIL: before the game runs one usercmd of an active client, bots too. The plugin may change it.
	PCL void OnPreClientThink(client_t* client, usercmd_t* ucmd);
	// ANVIL: as the server copies a client's player state into a snapshot for them. The plugin may change the copy; the game's own is left.
	PCL void OnSnapshotPlayerState(client_t* client, playerState_t* ps);
	// ANVIL: after that, for a snapshot of the live game. Setting isAdded to qtrue shows this client, and no other, a player who isn't on the server: entity and state, zeroed before the call, with one client number in entity->number and state->clientIndex, from sv_maxclients to 63. Any other number is ignored.
	PCL void OnSnapshotExtraPlayer(client_t* client, entityState_t* entity, clientState_t* state, qboolean* isAdded);
	// ANVIL: after that, for a snapshot of the live game. Setting namedClientNum, -1 before the call, to another client number makes this client's game draw that player's name over their head, where it sees them. state is the player state this client is sent. name, 32 bytes and empty before the call, is the name this client's game gets for them instead of their own while they're named and 250 ms after, unless it stays empty.
	PCL void OnSnapshotNamedPlayer(client_t* client, const playerState_t* state, int* namedClientNum, char* name);
	// ANVIL: before the menu response the client in slot sent is notified to scripts. Setting isTaken to qtrue keeps the engine from notifying it.
	PCL void OnMenuResponse(int slot, const char* menu, const char* response, qboolean *isTaken);
	// ANVIL: as ClientThink_real sets the move speed of the client in slot from g_speed, just before its Pmove, bots too. The plugin may change speed.
	PCL void OnClientMoveSpeed(int slot, int *speed);
	// ANVIL: once a server frame for each spectator in slot who follows a player, after their state became a copy of that player's. Setting hasOwnHud to qtrue sends them their own archived hudelems in place of that player's.
	PCL void OnSpectatorHud(int slot, qboolean *hasOwnHud);
	// ANVIL: during the Pmove of the player in slot, bots too, after its ground trace started all in solid and pushed them out to a free spot. liftUnits is how far up it moved them in all, negative for down.
	PCL void OnPushedOutOfSolid(int slot, const float *liftUnits);
	// ANVIL: as the player in slot fires trigger, bots too: by use, during their usercmd, as stock notifies "trigger" on what they used (a turret too); or by damage, as a trigger_damage fires: during the usercmd for a bullet or a melee hit, at a server frame for a missile or a blast.
	PCL void OnTriggerFired(int slot, gentity_t *trigger);
	// ANVIL: as a map's scripts finish compiling, before the engine frees the field names only the compiler held. gScrCompilePub.canonicalStrings then maps each name's script string to the canonical id that names fields.
	PCL void OnScriptsLoaded();
	// ANVIL: during the Pmove of the player in slot, bots too, where its ground trace finds a jump meeting ground too steep to stand on (a bounce, landed qfalse) or the player landing on walkable ground from the air (landed qtrue). origin is where the trace's box touched, and mins and maxs the box, crouched or prone as the player is.
	PCL void OnGroundContact(int slot, qboolean landed, const float *origin, const float *mins, const float *maxs);
	// ANVIL: during the Pmove of the player in slot, bots too, each time its ground trace meets ground too steep to stand on: every step of a slide, and a bounce, just before its OnGroundContact.
	PCL void OnSteepGround(int slot);
	PCL void OnPreFastRestart();
	PCL void OnExitLevel();
	PCL void OnPostFastRestart();
	PCL void OnPreGameRestart(int savepersist);
	PCL void OnPostGameRestart(int savepersist);
	PCL void OnSpawnServer();
	PCL void OnFrame();
	PCL void OnOneSecond();
	PCL void OnTenSeconds();
	PCL void OnUdpNetEvent(netadr_t* from, void* data, int size, qboolean* returnNow);
	PCL void OnUdpNetSend(netadr_t* to, void* data, int len, qboolean* returnNow);
	PCL void OnPlayerConnect(int clientnum, netadr_t* netaddress, char* pbguid, char* userinfo, int authstatus, char* deniedmsg,  int deniedmsgbufmaxlen);
	PCL void OnPlayerDC(client_t* client, const char* reason);
	PCL void OnClientSpawn(gentity_t* ent);
	PCL void OnClientEnterWorld(client_t* client);
	PCL void OnClientUserinfoChanged(client_t* client);
	PCL void OnClientCommand(client_t* client, const char* command);
	PCL void OnClientMoveCommand(client_t* client, usercmd_t* ucmd);
	PCL void OnPlayerKilled(gentity_t* self, gentity_t* inflictor, gentity_t* attacker, int damage, int meansOfDeath, int iWeapon, hitLocation_t hitLocation);
	PCL void OnPlayerWantReservedSlot(netadr_t* from, char* pbguid, char* userinfo, int authstate, qboolean *isallowed);
	PCL void OnModuleLoaded(client_t* client, char* fullpath, long checksum);
	PCL void OnScreenshotArrived(client_t* client, const char* path);
	PCL void OnDemoArrived(client_t* client, const char *demoname);
	PCL void OnScrUsercallFunction(const char* function_name);
	PCL void OnScrUsercallMethod(const char* method_name, int clientnum);
	
	//Following function gets called when the player has basic authentication completed. Here we got a pbguid, the uid which is a short steamid, rejectmsg can be written a text to but never exceed 1023 characters, returnNow will keep the client idle when set to true, client_t*
	PCL void OnPlayerGotAuthInfo(netadr_t* from, uint64_t* playerid, uint64_t *steamid, char *rejectmsg /*never exceed a limit of 1023 chars*/, qboolean *returnNow, client_t* cl); //an unverified playerid, SteamID "steamIdPending" and "clanIdPending" is not getting verified yet at all - you can get this info from client_t* structure
  PCL void OnPlayerAddBan(baninfo_t* baninfo);
  PCL void OnPlayerGetBanStatus(baninfo_t* baninfo, char* message, int len);
  PCL void OnPlayerRemoveBan(baninfo_t* baninfo);
  PCL void OnTerminate(); //Plugins using threads have to listen to this and terminate all threads without keeping critical sections locked. Plugins are susposed not to return from this functions until all child threads are terminated
