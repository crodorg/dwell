#include <X11/XF86keysym.h>
/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 2;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */

#include "theme.h" /* ../theme.h: colors and fonts, shared with dmenu */

static const char *fonts[] = {
THEME_UI_FONT ":size=" THEME_BAR_PT,
"Symbols Nerd Font:size=" THEME_BAR_PT,
"Font Awesome 6 Free:size=" THEME_BAR_PT,
/* Monochrome symbol fallbacks only. A color/BGRA font here (was "Noto Color
 * Emoji") makes libXft emit a RENDER request dwm's non-32-bit bar drawable
 * rejects with BadLength; dwm's xerror() turns that into exit(), killing the
 * whole X session when an exotic glyph (e.g. a music title) reaches the bar.
 * Mirrors st's proven monochrome fallback set. */
"Noto Sans Symbols 2:size=" THEME_BAR_PT,
"IosevkaTerm Nerd Font Mono:size=" THEME_BAR_PT
};

static const char dmenufont[] = THEME_UI_FONT ":size=" THEME_FONT_PT;

static const char *colors[][3] = {
	/*               fg        bg          border       */
	[SchemeNorm] = { THEME_FG, THEME_BG1,  THEME_BG2    },
	[SchemeSel]  = { THEME_FG, THEME_BG2,  THEME_ACCENT },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5" };
static const char barlogo[] = "\xef\x8c\xae "; /* nf-linux-void + a gap before tag 1; L launcher, M keys, R power (buttons[]) */

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class           instance    title   tags mask   isfloating  monitor */
	{ "st-256color",   NULL,       NULL,   0,          0,          -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod1Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", THEME_BG, "-nf", THEME_FG, "-sb", THEME_ACCENT, "-sf", THEME_BG, NULL };
static const char *termcmd[]  = { "st", NULL };
static const char *fire[]  = { "firefox", NULL };

/* cycle to the adjacent tag (wraps): Alt+Left/Right, Alt+[ and Alt+] */
static void
shiftview(const Arg *arg)
{
	Arg a;
	unsigned int cur = selmon->tagset[selmon->seltags] & TAGMASK;
	if (arg->i > 0)
		a.ui = (cur << 1) | (cur >> (LENGTH(tags) - 1));
	else
		a.ui = (cur >> 1) | (cur << (LENGTH(tags) - 1));
	a.ui &= TAGMASK;
	view(&a);
}

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY, 			            XK_p, 	   spawn, 	       SHCMD("$HOME/.local/bin/dmenu-launcher") }, /* launcher menu */
	{ MODKEY|ShiftMask, 		    XK_p, 	   spawn, 	       SHCMD("$HOME/.local/bin/dmenu-pass") }, /* passwords */
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } }, /* terminal */
	{ MODKEY, 			            XK_w, 	   spawn, 	       {.v = fire } }, /* firefox */
	{ MODKEY|ShiftMask,             XK_n,      spawn,          SHCMD("dunstctl history-pop") }, /* notification: bring back the last one */
	{ MODKEY|ControlMask,           XK_n,      spawn,          SHCMD("dunstctl context") }, /* notification: its actions/links in dmenu */
	{ MODKEY, 			            XK_a, 	   spawn, 	       SHCMD("audioswitch") }, /* audio output switch */
	{ MODKEY|ControlMask,           XK_m,      spawn,          SHCMD("mic-mute") }, /* mic mute toggle */
	{ 0, XF86XK_AudioMicMute,       spawn,                     SHCMD("mic-mute") },
	{ MODKEY, 			            XK_BackSpace, spawn, 	   SHCMD("BLOCK_BUTTON=1 $HOME/.local/bin/statusbar/sb-power") }, /* power menu */
	{ MODKEY, 			            XK_equal,  spawn, 	       SHCMD("~/.local/bin/volume up") }, /* volume up */
	{ MODKEY, 			            XK_minus,  spawn, 	       SHCMD("~/.local/bin/volume down") }, /* volume down */
	{ MODKEY|ShiftMask, 	        XK_equal,  spawn, 	       SHCMD("~/.local/bin/volume mute") }, /* volume mute */
	{ MODKEY, 	                    XK_grave,   spawn, 	       SHCMD("BLOCK_BUTTON=2 $HOME/.local/bin/statusbar/sb-music") }, /* music play/pause (the bar's picked player) */
	{ MODKEY|ShiftMask,             XK_grave,   spawn,         SHCMD("BLOCK_BUTTON=1 $HOME/.local/bin/statusbar/sb-music") }, /* now-playing card (bar L twin) */
	{ MODKEY|ShiftMask,             XK_a,       spawn,         SHCMD("BLOCK_BUTTON=6 $HOME/.local/bin/statusbar/sb-music; sbar refresh music") }, /* player pick (bar shift+L twin) */
	{ MODKEY|ShiftMask,             XK_e,       spawn,         SHCMD("BLOCK_BUTTON=1 $HOME/.local/bin/statusbar/sb-battery; sbar refresh battery") }, /* power profile (bar L twin) */
	{ MODKEY|ControlMask,           XK_bracketright, spawn,    SHCMD("playerctl next") }, /* music next */
	{ MODKEY|ControlMask,           XK_bracketleft, spawn,     SHCMD("playerctl previous") }, /* music previous */
	{ MODKEY,                       XK_b,      togglebar,      {0} }, /* toggle bar */
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } }, /* focus next window */
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } }, /* focus previous window */
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } }, /* more masters */
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } }, /* fewer masters */
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} }, /* shrink master */
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} }, /* grow master */
	{ MODKEY,                       XK_Return, zoom,           {0} }, /* zoom (swap with master) */
	{ MODKEY,                       XK_Tab,    view,           {0} }, /* previous tag */
	{ MODKEY,                       XK_Left,   shiftview,      {.i = -1 } }, /* tag left (wraps) */
	{ MODKEY,                       XK_Right,  shiftview,      {.i = +1 } }, /* tag right (wraps) */
	{ MODKEY,                       XK_bracketleft,  shiftview, {.i = -1 } }, /* tag left (wraps) */
	{ MODKEY,                       XK_bracketright, shiftview, {.i = +1 } }, /* tag right (wraps) */
	{ MODKEY|ShiftMask,             XK_c,      killclient,     {0} }, /* close window */
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} }, /* layout: tile */
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[1]} }, /* layout: floating */
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} }, /* layout: monocle */
	{ MODKEY,                       XK_space,  setlayout,      {0} }, /* layout: toggle last */
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} }, /* toggle floating */
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } }, /* view all tags */
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } }, /* window on all tags */
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } }, /* focus monitor left */
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } }, /* focus monitor right */
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } }, /* move window to monitor left */
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } }, /* move window to monitor right */
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ 0, XF86XK_AudioRaiseVolume, 	spawn, 			           SHCMD("~/.local/bin/volume up") },
	{ 0, XF86XK_AudioLowerVolume, 	spawn, 			           SHCMD("~/.local/bin/volume down") },
	{ 0, XF86XK_AudioMute, 		    spawn, 			           SHCMD("~/.local/bin/volume mute") },
    { 0, XF86XK_AudioPlay,          spawn,                     SHCMD("BLOCK_BUTTON=2 $HOME/.local/bin/statusbar/sb-music") }, /* media keys follow the bar's picked player */
    { 0, XF86XK_AudioNext,          spawn,                     SHCMD("BLOCK_BUTTON=8 $HOME/.local/bin/statusbar/sb-music") },
    { 0, XF86XK_AudioPrev,          spawn,                     SHCMD("BLOCK_BUTTON=7 $HOME/.local/bin/statusbar/sb-music") },
    { 0, XF86XK_MonBrightnessUp,    spawn,                     SHCMD("brightnessctl s 5%+") },
    { 0, XF86XK_MonBrightnessDown,  spawn,                     SHCMD("brightnessctl s 5%-") },
	{ MODKEY,                       XK_e,      spawn,          SHCMD("dmenu-emoji") }, /* emoji picker */
	{ MODKEY,                       XK_v,      spawn,          SHCMD("dmenu-cliphist") }, /* clipboard history */
	{ MODKEY|ShiftMask,             XK_slash,  spawn,          SHCMD("dmenu-keys") }, /* this cheat sheet (Alt+?) */
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} }, /* quit dwm (ends X session) */
	{ MODKEY|ShiftMask,             XK_w,      spawn,          SHCMD("dmenu-wifi") }, /* wifi menu */
	{ MODKEY|ShiftMask,             XK_b,      spawn,          SHCMD("dmenu-bluetooth") }, /* bluetooth menu */
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLogo,              0,              Button1,        spawn,          SHCMD("$HOME/.local/bin/dmenu-launcher") },
	{ ClkLogo,              0,              Button2,        spawn,          SHCMD("$HOME/.local/bin/dmenu-keys") },
	{ ClkLogo,              0,              Button3,        spawn,          SHCMD("BLOCK_BUTTON=1 $HOME/.local/bin/statusbar/sb-power") },
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button1,        statusclick,    {.i = 1} },
	{ ClkStatusText,        0,              Button2,        statusclick,    {.i = 2} },
	{ ClkStatusText,        0,              Button3,        statusclick,    {.i = 3} },
	{ ClkStatusText,        0,              Button4,        statusclick,    {.i = 4} },
	{ ClkStatusText,        0,              Button5,        statusclick,    {.i = 5} },
	{ ClkStatusText,        ShiftMask,      Button1,        statusclick,    {.i = 6} },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

