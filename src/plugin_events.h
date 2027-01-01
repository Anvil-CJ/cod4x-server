/*
===========================================================================
    Copyright (C) 2010-2013  Ninja and TheKelm

    This file is part of CoD4X18-Server source code.

    CoD4X18-Server source code is free software: you can redistribute it and/or modify
    it under the terms of the GNU Affero General Public License as
    published by the Free Software Foundation, either version 3 of the
    License, or (at your option) any later version.

    CoD4X18-Server source code is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Affero General Public License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>
===========================================================================
*/



//typedef char[32] plugin_event_t;

enum PluginEvents{
    // plugin handling events

    //PLUGINS_ONINIT,
    PLUGINS_ONINFOREQUEST,

    // runtime events:

    PLUGINS_ONPLAYERDC,
    PLUGINS_ONPLAYERCONNECT,
    PLUGINS_ONEXITLEVEL,
    PLUGINS_ONMESSAGESENT,
    PLUGINS_ONFRAME,		//new
    PLUGINS_ONONESECOND,	// new
    PLUGINS_ONTENSECONDS,
    PLUGINS_ONCLIENTAUTHORIZED,	// new
    PLUGINS_ONCLIENTSPAWN,
    PLUGINS_ONCLIENTENTERWORLD,
    PLUGINS_ONTCPSERVERPACKET,	// new
    PLUGINS_ONUDPNETEVENT,
    PLUGINS_ONUDPNETSEND,
    PLUGINS_ONSPAWNSERVER,
    PLUGINS_ONPREFASTRESTART,
    PLUGINS_ONPOSTFASTRESTART,
    PLUGINS_ONPREGAMERESTART,
    PLUGINS_ONPOSTGAMERESTART,
    PLUGINS_ONCLIENTUSERINFOCHANGED,
    PLUGINS_ONCLIENTCOMMAND,
    PLUGINS_ONCLIENTMOVECOMMAND,
    PLUGINS_ONPLAYERKILLED,
    PLUGINS_ONPLAYERWANTRESERVEDSLOT,
    PLUGINS_ONFSSTARTED,
    PLUGINS_ONPLAYERGOTAUTHINFO,
    PLUGINS_ONPLAYERADDBAN,
    PLUGINS_ONPLAYERGETBANSTATUS,
    PLUGINS_ONPLAYERREMOVEBAN,
    PLUGINS_ONMODULELOADED,
    PLUGINS_ONSCRUSERCALLFUNCTION,
    PLUGINS_ONSCRUSERCALLMETHOD,
    PLUGINS_ONSCREENSHOTARRIVED,
    PLUGINS_ONDEMOARRIVED,
    PLUGINS_ONTERMINATE,
    PLUGINS_ONMESSAGESENTTO, // ANVIL: fired by G_SayTo, so a plugin can keep chat from one recipient.
    PLUGINS_ONPRECLIENTTHINK, // ANVIL: fired by SV_ClientThink, so a plugin can change a usercmd before it runs.
    PLUGINS_ONSNAPSHOTPLAYERSTATE, // ANVIL: fired by SV_BuildClientSnapshot, so a plugin can change the player state a client is sent.
    PLUGINS_ONMENURESPONSE, // ANVIL: fired by Cmd_MenuResponse_f, so a plugin can take a menu response and notify it later.
    PLUGINS_ONCLIENTMOVESPEED, // ANVIL: fired by ClientThink_real, so a plugin can set one client's move speed.
    PLUGINS_ONSPECTATORHUD, // ANVIL: fired by HudElem_UpdateSpectator, so a plugin can give a following spectator their own archived hudelems.
    PLUGINS_ONPUSHEDOUTOFSOLID, // ANVIL: fired by PM_GroundTrace, so a plugin can tell elevators.
    PLUGINS_ONROCKETPUSH, // ANVIL: fired by Weapon_RocketLauncher_Fire, so a plugin can choose the direction of the shooter's push.
    PLUGINS_ONPLANENUDGE, // ANVIL: fired by PM_NudgeOffPlane, so a plugin can choose the float steps of the nudge for one player, 0 for stock's.
    PLUGINS_ONTRIGGERFIRED, // ANVIL: fired by G_OnTriggerFired, so a plugin can tell which player fired a trigger by use or damage.
    PLUGINS_ONSCRIPTSLOADED, // ANVIL: fired by Scr_EndLoadScripts, so a plugin can read the field names while they still exist.
    PLUGINS_ONGROUNDCONTACT, // ANVIL: fired by PM_GroundTrace, so a plugin can tell where a bounce or a landing touched.
    PLUGINS_ONSTEEPGROUND, // ANVIL: fired by PM_GroundTrace, so a plugin can tell sliding.
    PLUGINS_ONSNAPSHOTEXTRAPLAYER, // ANVIL: fired by SV_BuildClientSnapshot, so a plugin can show one client a player who isn't on the server.
    PLUGINS_ONSNAPSHOTNAMEDPLAYER, // ANVIL: fired by SV_BuildClientSnapshot, so a plugin can show one client a player's name over their head.
    PLUGINS_ITEMCOUNT

};

extern char PHandler_Events[PLUGINS_ITEMCOUNT][32]; // defined in plugin_handler.c
