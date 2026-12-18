/*
 * Rogue definitions and variable declarations
 *
 * @(#)rogue.h	5.42 (Berkeley) 08/06/83
 *
 * Rogue: Exploring the Dungeons of Doom
 * Copyright (C) 1980-1983, 1985, 1999 Michael Toy, Ken Arnold and Glenn Wichman
 * All rights reserved.
 *
 * C++17 port, 2026.
 *
 * See the file LICENSE.TXT for full copyright and licensing information.
 */
#pragma once

#include <cstdarg>
#include <cstdio>
#include <algorithm>
#include <string>

#include "extern.h"

#undef lines

/*
 * Maximum number of different things
 */
constexpr int MAXROOMS    = 9;
constexpr int MAXTHINGS   = 9;
constexpr int MAXOBJ      = 9;
constexpr int MAXPACK     = 23;
constexpr int MAXTRAPS    = 10;
constexpr int AMULETLEVEL = 26;
constexpr int NUMTHINGS   = 7;		/* number of types of things */
constexpr int MAXPASS     = 13;		/* upper limit on number of passages */
constexpr int NUMLINES    = 24;
constexpr int NUMCOLS     = 80;
constexpr int STATLINE    = NUMLINES - 1;
constexpr int BORE_LEVEL  = 50;

/*
 * return values for get functions
 */
constexpr int NORM  = 0;	/* normal exit */
constexpr int QUIT  = 1;	/* quit option setting */
constexpr int MINUS = 2;	/* back up one option */

/*
 * inventory types
 */
constexpr int INV_OVER  = 0;
constexpr int INV_SLOW  = 1;
constexpr int INV_CLEAR = 2;

/*
 * things that appear on the screens
 */
constexpr char PASSAGE = '#';
constexpr char DOOR = '+';
constexpr char FLOOR = '.';
constexpr char PLAYER = '@';
constexpr char TRAP = '^';
constexpr char STAIRS = '%';
constexpr char GOLD = '*';
constexpr char POTION = '!';
constexpr char SCROLL = '?';
constexpr char MAGIC = '$';
constexpr char FOOD = ':';
constexpr char WEAPON = ')';
constexpr char ARMOR = ']';
constexpr char AMULET = ',';
constexpr char RING = '=';
constexpr char STICK = '/';
constexpr int CALLABLE = -1;
constexpr int R_OR_S = -2;

/*
 * Various constants
 */
constexpr int HEALTIME = 30;
constexpr int HUHDURATION = 20;
constexpr int SEEDURATION = 850;
constexpr int HUNGERTIME = 1300;
constexpr int MORETIME = 150;
constexpr int STOMACHSIZE = 2000;
constexpr int STARVETIME = 850;
constexpr int ESCAPE = 27;
constexpr int LEFT = 0;
constexpr int RIGHT = 1;
constexpr int BOLT_LENGTH = 6;
constexpr int LAMPDIST = 3;
#ifdef MASTER
#ifndef PASSWD
#define	PASSWD		"mTBellIQOsLNA"
#endif
#endif

/*
 * Save against things
 */
constexpr int VS_POISON = 00;
constexpr int VS_PARALYZATION = 00;
constexpr int VS_DEATH = 00;
constexpr int VS_BREATH = 02;
constexpr int VS_MAGIC = 03;

/*
 * Various flag bits
 */
/* flags for rooms */
constexpr int ISDARK = 0000001;	/* room is dark */
constexpr int ISGONE = 0000002;	/* room is gone (a corridor) */
constexpr int ISMAZE = 0000004;	/* room is gone (a corridor) */

/* flags for objects */
constexpr int ISCURSED = 000001;	/* object is cursed */
constexpr int ISKNOW = 0000002;	/* player knows details about the object */
constexpr int ISMISL = 0000004;	/* object is a missile type */
constexpr int ISMANY = 0000010;	/* object comes in groups */
/*	ISFOUND 0000020		...is used for both objects and creatures */
constexpr int ISPROT = 0000040;	/* armor is permanently protected */

/* flags for creatures */
constexpr int CANHUH = 0000001;	/* creature can confuse */
constexpr int CANSEE = 0000002;	/* creature can see invisible creatures */
constexpr int ISBLIND = 0000004;	/* creature is blind */
constexpr int ISCANC = 0000010;	/* creature has special qualities cancelled */
constexpr int ISLEVIT = 0000010;	/* hero is levitating */
constexpr int ISFOUND = 0000020;	/* creature has been seen (used for objects) */
constexpr int ISGREED = 0000040;	/* creature runs to protect gold */
constexpr int ISHASTE = 0000100;	/* creature has been hastened */
constexpr int ISTARGET = 000200;	/* creature is the target of an 'f' command */
constexpr int ISHELD = 0000400;	/* creature has been held */
constexpr int ISHUH = 0001000;	/* creature is confused */
constexpr int ISINVIS = 0002000;	/* creature is invisible */
constexpr int ISMEAN = 0004000;	/* creature can wake when player enters room */
constexpr int ISHALU = 0004000;	/* hero is on acid trip */
constexpr int ISREGEN = 0010000;	/* creature can regenerate */
constexpr int ISRUN = 0020000;	/* creature is running at the player */
constexpr int SEEMONST = 040000;	/* hero can detect unseen monsters */
constexpr int ISFLY = 0040000;	/* creature can fly */
constexpr int ISSLOW = 0100000;	/* creature has been slowed */

/*
 * Flags for level map
 */
constexpr int F_PASS = 0x80;	/* is a passageway */
constexpr int F_SEEN = 0x40;	/* have seen this spot before */
constexpr int F_DROPPED = 0x20;	/* object was dropped here */
constexpr int F_LOCKED = 0x20;	/* door is locked */
constexpr int F_REAL = 0x10;	/* what you see is what you get */
constexpr int F_PNUM = 0x0f;	/* passage number mask */
constexpr int F_TMASK = 0x07;	/* trap number mask */

/*
 * Trap types
 */
constexpr int T_DOOR = 00;
constexpr int T_ARROW = 01;
constexpr int T_SLEEP = 02;
constexpr int T_BEAR = 03;
constexpr int T_TELEP = 04;
constexpr int T_DART = 05;
constexpr int T_RUST = 06;
constexpr int T_MYST = 07;
constexpr int NTRAPS = 8;

/*
 * Potion types
 */
constexpr int P_CONFUSE = 0;
constexpr int P_LSD = 1;
constexpr int P_POISON = 2;
constexpr int P_STRENGTH = 3;
constexpr int P_SEEINVIS = 4;
constexpr int P_HEALING = 5;
constexpr int P_MFIND = 6;
constexpr int P_TFIND = 7;
constexpr int P_RAISE = 8;
constexpr int P_XHEAL = 9;
constexpr int P_HASTE = 10;
constexpr int P_RESTORE = 11;
constexpr int P_BLIND = 12;
constexpr int P_LEVIT = 13;
constexpr int MAXPOTIONS = 14;

/*
 * Scroll types
 */
constexpr int S_CONFUSE = 0;
constexpr int S_MAP = 1;
constexpr int S_HOLD = 2;
constexpr int S_SLEEP = 3;
constexpr int S_ARMOR = 4;
constexpr int S_ID_POTION = 5;
constexpr int S_ID_SCROLL = 6;
constexpr int S_ID_WEAPON = 7;
constexpr int S_ID_ARMOR = 8;
constexpr int S_ID_R_OR_S = 9;
constexpr int S_SCARE = 10;
constexpr int S_FDET = 11;
constexpr int S_TELEP = 12;
constexpr int S_ENCH = 13;
constexpr int S_CREATE = 14;
constexpr int S_REMOVE = 15;
constexpr int S_AGGR = 16;
constexpr int S_PROTECT = 17;
constexpr int MAXSCROLLS = 18;

/*
 * Weapon types
 */
constexpr int MACE = 0;
constexpr int SWORD = 1;
constexpr int BOW = 2;
constexpr int ARROW = 3;
constexpr int DAGGER = 4;
constexpr int TWOSWORD = 5;
constexpr int DART = 6;
constexpr int SHIRAKEN = 7;
constexpr int SPEAR = 8;
constexpr int FLAME = 9;	/* fake entry for dragon breath (ick) */
constexpr int MAXWEAPONS = 9;	/* this should equal FLAME */

/*
 * Armor types
 */
constexpr int LEATHER = 0;
constexpr int RING_MAIL = 1;
constexpr int STUDDED_LEATHER = 2;
constexpr int SCALE_MAIL = 3;
constexpr int CHAIN_MAIL = 4;
constexpr int SPLINT_MAIL = 5;
constexpr int BANDED_MAIL = 6;
constexpr int PLATE_MAIL = 7;
constexpr int MAXARMORS = 8;

/*
 * Ring types
 */
constexpr int R_PROTECT = 0;
constexpr int R_ADDSTR = 1;
constexpr int R_SUSTSTR = 2;
constexpr int R_SEARCH = 3;
constexpr int R_SEEINVIS = 4;
constexpr int R_NOP = 5;
constexpr int R_AGGR = 6;
constexpr int R_ADDHIT = 7;
constexpr int R_ADDDAM = 8;
constexpr int R_REGEN = 9;
constexpr int R_DIGEST = 10;
constexpr int R_TELEPORT = 11;
constexpr int R_STEALTH = 12;
constexpr int R_SUSTARM = 13;
constexpr int MAXRINGS = 14;

/*
 * Rod/Wand/Staff types
 */
constexpr int WS_LIGHT = 0;
constexpr int WS_INVIS = 1;
constexpr int WS_ELECT = 2;
constexpr int WS_FIRE = 3;
constexpr int WS_COLD = 4;
constexpr int WS_POLYMORPH = 5;
constexpr int WS_MISSILE = 6;
constexpr int WS_HASTE_M = 7;
constexpr int WS_SLOW_M = 8;
constexpr int WS_DRAIN = 9;
constexpr int WS_NOP = 10;
constexpr int WS_TELAWAY = 11;
constexpr int WS_TELTO = 12;
constexpr int WS_CANCEL = 13;
constexpr int MAXSTICKS = 14;

/*
 * Now we define the structures and types
 */

/*
 * Help list
 */
struct h_list {
    char h_ch;
    const char *h_desc;
    bool h_print;
};

/*
 * Coordinate data type
 */
struct coord {
    int x;
    int y;
};

inline bool ce(const coord &a, const coord &b) { return a.x == b.x && a.y == b.y; }

typedef unsigned int str_t;

/*
 * Stuff about objects
 */
struct obj_info {
    const char *oi_name;
    int oi_prob;
    int oi_worth;
    std::string oi_guess;		/* what the player called it ("" = nothing) */
    bool oi_know;
};

/*
 * Room structure
 */
struct room {
    coord r_pos;			/* Upper left corner */
    coord r_max;			/* Size of room */
    coord r_gold;			/* Where the gold is */
    int r_goldval;			/* How much the gold is worth */
    short r_flags;			/* info about the room */
    int r_nexits;			/* Number of exits */
    coord r_exit[12];			/* Where the exits are */
};

/*
 * Structure describing a fighting being
 */
struct stats {
    str_t s_str;			/* Strength */
    int s_exp;				/* Experience */
    int s_lvl;				/* level of mastery */
    int s_arm;				/* Armor class */
    int s_hpt;				/* Hit points */
    char s_dmg[13];			/* String describing damage done */
    int  s_maxhp;			/* Max hit points */
};

/*
 * Structure for monsters, the player and objects.
 *
 * The original C code used a union of a "monster" and an "object" view of
 * the same memory.  In C++ reading the inactive member of a union is
 * undefined behaviour, so both views now live side by side in one struct.
 */
struct THING {
    THING *l_next = nullptr;		/* Next pointer in link */
    THING *l_prev = nullptr;		/* Previous pointer in link */

    /* --- monster / player part --- */
    coord t_pos{};			/* Position */
    bool t_turn = false;		/* If slowed, is it a turn to move */
    char t_type = 0;			/* What it is */
    char t_disguise = 0;		/* What mimic looks like */
    char t_oldch = 0;			/* Character that was where it was */
    coord *t_dest = nullptr;		/* Where it is running to */
    int t_flags = 0;			/* State word */
    struct stats t_stats{};		/* Physical description */
    struct room *t_room = nullptr;	/* Current room for thing */
    THING *t_pack = nullptr;		/* What the thing is carrying */
    int t_reserved = 0;			/* Used while saving/restoring */

    /* --- object part --- */
    int o_type = 0;			/* What kind of object it is */
    coord o_pos{};			/* Where it lives on the screen */
    const char *o_text = nullptr;	/* What it says if you read it */
    int o_launch = 0;			/* What you need to launch it */
    char o_packch = 0;			/* What character it is in the pack */
    char o_damage[8] = {};		/* Damage if used like sword */
    char o_hurldmg[8] = {};		/* Damage if thrown */
    int o_count = 0;			/* count for plural objects */
    int o_which = 0;			/* Which object of a type it is */
    int o_hplus = 0;			/* Plusses to hit */
    int o_dplus = 0;			/* Plusses to damage */
    union {
	int o_arm;			/* Armor protection */
	int o_charges;			/* Charges left in a stick */
	int o_goldval;			/* Value of a pile of gold */
    };
    int o_flags = 0;			/* information about objects */
    int o_group = 0;			/* group number for this object */
    std::string o_label;		/* What the player called it ("" = nothing) */

    THING() : o_arm(0) {}
};

/*
 * describe a place on the level map
 */
struct PLACE {
    char p_ch;
    char p_flags;
    THING *p_monst;
};

/*
 * Array containing information on all the various types of monsters
 */
struct monster {
    const char *m_name;			/* What to call the monster */
    int m_carry;			/* Probability of carrying something */
    int m_flags;			/* things about the monster */
    struct stats m_stats;		/* Initial stats */
};

/*
 * External variables
 */

extern bool	after, again, allscore, amulet, door_stop, fight_flush,
		firstmove, has_hit, inv_describe, jump, kamikaze,
		lower_msg, move_on, msg_esc, pack_used[],
		passgo, playing, q_comm, running, save_msg, see_floor,
		seenstairs, stat_msg, terse, to_death, tombstone;

extern char	dir_ch, file_name[], home[], huh[], l_last_comm, l_last_dir,
		last_comm, last_dir, outbuf[], runch, take;

extern char	*s_names[];
extern const char *inv_t_name[], *Numname, *p_colors[], *r_stones[],
		*release, *tr_name[], *ws_made[], *ws_type[];

extern int	a_class[], count, food_left, hungry_state, inpack,
		inv_type, lastscore, level, max_hit, max_level, mpos,
		n_objs, no_command, no_food, no_move, noscore, ntraps, purse,
		quiet, vf_hit;

extern unsigned int	numscores;

extern int	dnum, e_levels[], seed;

extern WINDOW	*hw;

extern coord	delta, oldpos, stairs;

extern PLACE	places[];

extern THING	*cur_armor, *cur_ring[], *cur_weapon, *l_last_pick,
		*last_pick, *lvl_obj, *mlist, player;

extern struct h_list	helpstr[];

extern struct room	*oldrp, passages[], rooms[];

extern struct stats	max_stats;

extern struct monster	monsters[];

extern struct obj_info	arm_info[], pot_info[], ring_info[],
			scr_info[], things[], ws_info[], weap_info[];

/*
 * Convenience accessors (these were preprocessor macros in the C version)
 */
inline coord	&hero    = player.t_pos;
inline struct stats &pstats = player.t_stats;
inline THING	*&pack   = player.t_pack;
inline struct room *&proom = player.t_room;
inline int	&max_hp  = player.t_stats.s_maxhp;

inline THING *&next(THING *ptr) { return ptr->l_next; }
inline THING *&prev(THING *ptr) { return ptr->l_prev; }

constexpr int place_index(int y, int x) { return (x << 5) + y; }
inline PLACE *INDEX(int y, int x) { return &places[place_index(y, x)]; }
inline char  &chat(int y, int x) { return places[place_index(y, x)].p_ch; }
inline char  &flat(int y, int x) { return places[place_index(y, x)].p_flags; }
inline THING *&moat(int y, int x) { return places[place_index(y, x)].p_monst; }
inline char winat(int y, int x)
{
    return moat(y, x) != nullptr ? moat(y, x)->t_disguise : chat(y, x);
}
#define unc(cp)		(cp).y, (cp).x

inline bool on(const THING &thing, int flag) { return (thing.t_flags & flag) != 0; }

inline bool ISRING(int h, int r)
{
    return cur_ring[h] != nullptr && cur_ring[h]->o_which == r;
}
inline bool ISWEARING(int r) { return ISRING(LEFT, r) || ISRING(RIGHT, r); }
inline bool ISMULT(int type) { return type == POTION || type == SCROLL || type == FOOD; }
inline char CCHAR(chtype x) { return static_cast<char>(x & A_CHARTEXT); }

int	rnd(int range);
int	spread(int nm);
extern int level;
inline int GOLDCALC()   { return rnd(50 + 10 * level) + 2; }
inline int BEARTIME()   { return spread(3); }
inline int SLEEPTIME()  { return spread(5); }
inline int HOLDTIME()   { return spread(2); }
inline int WANDERTIME() { return spread(70); }
inline int BEFORE()     { return spread(1); }
inline int AFTER()      { return spread(2); }

#ifdef MASTER
int	msg(const char *fmt, ...);
template <typename... Args>
inline void debug(const char *fmt, Args... args)
{
    if (wizard)
	msg(fmt, args...);
}
#endif

using daemon_fn = void (*)(int);

/*
 * Function types
 */
void	attach(THING *&list, THING *item);
void	detach(THING *&list, THING *item);
void	free_list(THING *&ptr);
void	addmsg(const char *fmt, ...);
bool	add_haste(bool potion);
void	add_pack(THING *obj, bool silent);
void	add_pass();
void	add_str(str_t *sp, int amt);
void	accnt_maze(int y, int x, int ny, int nx);
void	aggravate();
int	attack(THING *mp);
void	badcheck(const char *name, struct obj_info *info, int bound);
void	bounce(THING *weap, const char *mname, bool noend);
void	call();
void	call_it(struct obj_info *info);
bool	cansee(int y, int x);
int	center(const char *str);
void	chg_str(int amt);
void	check_level();
void	conn(int r1, int r2);
void	command();
void	create_obj();

void	current(THING *cur, const char *how, const char *where);
void	d_level();
void	death(char monst);
char	death_monst();
void	dig(int y, int x);
void	discard(THING *item);
void	discovered();
int	dist(int y1, int x1, int y2, int x2);
int	dist_cp(coord *c1, coord *c2);
int	do_chase(THING *th);
void	do_daemons(int flag);
void	do_fuses(int flag);
void	do_maze(struct room *rp);
void	do_motion(THING *obj, int ydelta, int xdelta);
void	do_move(int dy, int dx);
void	do_passages();
void	do_pot(int type, bool knowit);
void	do_rooms();
void	do_run(char ch);
void	do_zap();
void	doadd(const char *fmt, va_list args);
void	door(struct room *rm, coord *cp);
void	door_open(struct room *rp);
void	drain();
void	draw_room(struct room *rp);
void	drop();
void	eat();
size_t  encread(char *start, size_t size, FILE *inf);
size_t	encwrite(const char *start, size_t size, FILE *outf);
int	endmsg();
void	enter_room(coord *cp);
void	erase_lamp(coord *pos, struct room *rp);
int	exp_add(THING *tp);
void	extinguish(daemon_fn func);
void	fall(THING *obj, bool pr);
void	fire_bolt(coord *start, coord *dir, const char *name);
char	floor_at();
void	flush_type();
int	fight(coord *mp, THING *weap, bool thrown);
void	fix_stick(THING *cur);
void	fuse(daemon_fn func, int arg, int time, int type);
bool	get_dir();
int	gethand();
void	give_pack(THING *tp);
void	help();
void	hit(const char *er, const char *ee, bool noend);
void	horiz(struct room *rp, int starty);
void	leave_room(coord *cp);
void	lengthen(daemon_fn func, int xtime);
void	look(bool wakeup);
int	hit_monster(int y, int x, THING *obj);
void	identify();
void	illcom(int ch);
void	init_check();
void	init_colors();
void	init_materials();
void	init_names();
void	init_player();
void	init_probs();
void	init_stones();
void	init_weapon(THING *weap, int which);
bool	inventory(THING *list, int type);
void	invis_on();
void	killed(THING *tp, bool pr);
void	kill_daemon(daemon_fn func);
bool	lock_sc();
void	miss(const char *er, const char *ee, bool noend);
void	missile(int ydelta, int xdelta);
void	money(int value);
int	move_monst(THING *tp);
void	move_msg(THING *obj);
int	msg(const char *fmt, ...);
void	nameit(THING *obj, const char *type, const char *which, struct obj_info *op, const char *(*prfunc)(THING *));
void	new_level();
void	new_monster(THING *tp, char type, coord *cp);
void	numpass(int y, int x);
void	option();
void	open_score();
void	parse_opts(char *str);
void 	passnum();
const char	*pick_color(const char *col);
int	pick_one(struct obj_info *info, int nitems);
void	pick_up(char ch);
void	picky_inven();
void	pr_spec(struct obj_info *info, int nitems);
void	pr_list();
void	put_bool(void *b);
void	put_inv_t(void *ip);
void	put_str(void *str);
void	put_things();
void	putpass(coord *cp);
void	quaff();
void	raise_level();
char	randmonster(bool wander);
void	read_scroll();
void    relocate(THING *th, coord *new_loc);
void	remove_mon(coord *mp, THING *tp, bool waskill);
void	reset_last();
bool	restore(const char *file, char **envp);
int	ring_eat(int hand);
void	ring_on();
void	ring_off();
int	rnd(int range);
int	rnd_room();
int	roll(int number, int sides);
int	rs_save_file(FILE *savef);
int	rs_restore_file(FILE *inf);
void	runto(coord *runner);
void	rust_armor(THING *arm);
int	save(int which);
void	save_file(FILE *savef);
void	save_game();
int	save_throw(int which, THING *tp);
void	score(int amount, int flags, char monst);
void	search();
void	set_know(THING *obj, struct obj_info *info);
void	set_oldch(THING *tp, coord *cp);
void	setup();
void	shell();
bool	show_floor();
void	show_map();
void	show_win(const char *message);
int	sign(int nm);
int	spread(int nm);
void	start_daemon(daemon_fn func, int arg, int type);
void	start_score();
void	status();
int	step_ok(int ch);
void	strucpy(char *s1, const char *s2, int len);
int	swing(int at_lvl, int op_arm, int wplus);
void	take_off();
void	teleport();
void	total_winner();
void	thunk(THING *weap, const char *mname, bool noend);
void	treas_room();
void	turnref();
void	u_level();
void	uncurse(THING *obj);
void	unlock_sc();
void	vert(struct room *rp, int startx);
void	wait_for(int ch);
THING  *wake_monster(int y, int x);
void	wanderer();
void	waste_time();
void	wear();
void	whatis(bool insist, int type);
void	wield();

bool	chase(THING *tp, coord *ee);
bool	diag_ok(coord *sp, coord *ep);
bool	dropcheck(THING *obj);
bool	fallpos(coord *pos, coord *newpos);
bool	find_floor(struct room *rp, coord *cp, int limit, bool monst);
bool	is_magic(THING *obj);
bool    is_symlink(const char *sp);
bool	levit_check();
bool	pack_room(bool from_floor, THING *obj);
bool	roll_em(THING *thatt, THING *thdef, THING *weap, bool hurl);
bool	see_monst(THING *mp);
bool	seen_stairs();
bool	turn_ok(int y, int x);
bool	turn_see(bool turn_off);
void	turn_see_off(int = 0);
bool	is_current(THING *obj);
int	passwd();

char	be_trapped(coord *tc);
char	floor_ch();
char	pack_char();
char	readchar();
char	rnd_thing();

const char	*charge_str(THING *obj);
const char	*choose_str(const char *ts, const char *ns);
char	*inv_name(THING *obj, bool drop);
const char	*nullstr(THING *ignored);
char	*num(int n1, int n2, char type);
const char	*ring_num(THING *obj);
const char	*set_mname(THING *tp);
const char	*vowelstr(const char *str);

int	get_bool(void *vp, WINDOW *win);
int	get_inv_t(void *vp, WINDOW *win);
int	get_num(void *vp, WINDOW *win);
int	get_sf(void *vp, WINDOW *win);
int	get_str(void *vopt, WINDOW *win);
int	trip_ch(int y, int x, int ch);

coord	*find_dest(THING *tp);
coord	*rndmove(THING *who);

THING	*find_obj(int y, int x);
THING	*get_item(const char *purpose, int type);
THING	*leave_pack(THING *obj, bool newobj, bool all);
THING	*new_item();
THING	*new_thing();

struct room	*roomin(coord *cp);

#define MAXDAEMONS 20

extern struct delayed_action {
    int d_type;
    daemon_fn d_func;
    int d_arg;
    int d_time;
} d_list[MAXDAEMONS];

typedef struct {
    const char	*st_name;
    int		st_value;
} STONE;

extern int      total;
extern int      between;
extern int      group;
extern coord    nh;
extern const char *rainbow[];
extern int      cNCOLORS;
extern STONE    stones[];
extern int      cNSTONES;
extern const char *wood[];
extern int      cNWOOD;
extern const char *metal[];
extern int      cNMETAL;
