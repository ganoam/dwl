/*
 * See LICENSE file for copyright and license details.
 *
 * Interface config.h binds against: the argument/types plumbing and every
 * handler reachable from keys[], buttons[], layouts[] and rules[]. Extracted
 * from dwl.c so config.h parses standalone (clangd in editors), not only
 * mid-translation-unit. Handlers below are extern, not static, so a
 * config.h parsed on its own sees real declarations.
 */
#ifndef DWL_H
#define DWL_H

#include <libinput.h>
#include <linux/input-event-codes.h>
#include <stdint.h>
#include <wayland-server-protocol.h>
#include <wlr/types/wlr_keyboard.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/util/log.h>
#include <xkbcommon/xkbcommon.h>

typedef union {
	int i;
	uint32_t ui;
	float f;
	const void *v;
} Arg;

typedef struct Monitor Monitor;

typedef struct {
	unsigned int mod;
	unsigned int button;
	void (*func)(const Arg *);
	const Arg arg;
} Button;

typedef struct {
	uint32_t mod;
	xkb_keysym_t keysym;
	void (*func)(const Arg *);
	const Arg arg;
} Key;

typedef struct {
	const char *symbol;
	void (*arrange)(Monitor *);
} Layout;

typedef struct {
	const char *name;
	float mfact;
	int nmaster;
	float scale;
	const Layout *lt;
	enum wl_output_transform rr;
	int x, y;
} MonitorRule;

typedef struct {
	const char *id;
	const char *title;
	uint32_t tags;
	int isfloating;
	int monitor;
} Rule;

enum { CurNormal, CurPressed, CurMove, CurResize }; /* cursor */

/* handlers bindable in config.h keys[]/buttons[] */
void chvt(const Arg *arg);
void focusdir(const Arg *arg);
void focusmon(const Arg *arg);
void focusstack(const Arg *arg);
void incnmaster(const Arg *arg);
void killclient(const Arg *arg);
void moveresize(const Arg *arg);
void quit(const Arg *arg);
void setlayout(const Arg *arg);
void setmfact(const Arg *arg);
void spawn(const Arg *arg);
void tag(const Arg *arg);
void tagmon(const Arg *arg);
void tagmonandfocus(const Arg *arg);
void togglebar(const Arg *arg);
void togglefloating(const Arg *arg);
void togglefullscreen(const Arg *arg);
void toggletag(const Arg *arg);
void toggleview(const Arg *arg);
void view(const Arg *arg);
void zoom(const Arg *arg);

/* arrange functions bindable in config.h layouts[] */
void bstack(Monitor *m);
void bstackhoriz(Monitor *m);
void monocle(Monitor *m);
void tile(Monitor *m);

#endif
