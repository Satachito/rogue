/*
 * Regression tests for bugs fixed in the C++ port.
 *
 * The game code is linked in directly (main.cpp is compiled with
 * ROGUE_NO_MAIN).  Curses runs against /dev/null, with a pipe full of
 * spaces as keyboard input so that "--More--" prompts are answered.
 */

#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>

#include "rogue.h"

int rs_write_daemons(FILE *savef, struct delayed_action *d_list, int count);
int rs_read_daemons(FILE *inf, struct delayed_action *d_list, int count);
int rs_write_object_list(FILE *savef, THING *l);
int rs_read_object_list(FILE *inf, THING **list);
int rs_write_room_reference(FILE *savef, struct room *rp);
int rs_read_room_reference(FILE *inf, struct room **rp);

static int failures = 0;
static int checks = 0;

#define CHECK(cond)							\
    do {								\
	checks++;							\
	if (!(cond)) {							\
	    std::fprintf(stderr, "%s:%d: CHECK failed: %s\n",		\
			 __FILE__, __LINE__, #cond);			\
	    failures++;							\
	}								\
    } while (0)

static void
start_curses()
{
    int p[2];
    if (pipe(p) != 0)
	std::exit(2);
    std::string spaces(60000, ' ');
    if (write(p[1], spaces.data(), spaces.size()) < 0)
	std::exit(2);
    FILE *in = fdopen(p[0], "r");
    FILE *out = std::fopen("/dev/null", "w");
    if (newterm(const_cast<char *>("vt100"), out, in) == nullptr)
    {
	std::fprintf(stderr, "cannot start curses\n");
	std::exit(2);
    }
    hw = newwin(LINES, COLS, 0, 0);
}

static void
start_game()
{
    seed = dnum = 4242;
    init_probs();
    init_player();
    init_names();
    init_colors();
    init_stones();
    init_materials();
    level = 1;
    new_level();
    oldpos = hero;			/* as playit() does */
    oldrp = roomin(&hero);
    pstats.s_hpt = max_hp = 30000;	/* nothing should die in the tests */
}

static void
empty_pack()
{
    cur_weapon = cur_armor = cur_ring[LEFT] = cur_ring[RIGHT] = nullptr;
    last_pick = l_last_pick = nullptr;
    free_list(pack);
    inpack = 0;
    for (int i = 0; i < 26; i++)
	pack_used[i] = false;
}

static bool
in_list(THING *list, THING *item)
{
    for (; list != nullptr; list = next(list))
	if (list == item)
	    return true;
    return false;
}

/* The doubly linked pack list is consistent and letters are reserved. */
static void
check_pack_integrity()
{
    THING *prv = nullptr;
    int n = 0;
    for (THING *op = pack; op != nullptr; op = next(op))
    {
	CHECK(op->l_prev == prv);
	CHECK(op->o_packch >= 'a' && op->o_packch <= 'z');
	if (op->o_packch >= 'a' && op->o_packch <= 'z')
	    CHECK(pack_used[op->o_packch - 'a']);
	CHECK(!in_list(lvl_obj, op));
	prv = op;
	CHECK(++n <= MAXPACK);
	if (n > MAXPACK)
	    break;
    }
}

static THING *
make_potion(int which, int count)
{
    THING *obj = new_item();
    obj->o_type = POTION;
    obj->o_which = which;
    obj->o_count = count;
    return obj;
}

/*
 * Picking an object up off the floor when the pack is empty used to link
 * it into the pack without taking it off the floor's object list.
 */
static void
test_pickup_into_empty_pack()
{
    empty_pack();

    THING *elsewhere = new_item();
    elsewhere->o_type = FOOD;
    elsewhere->o_count = 1;
    elsewhere->o_pos = { hero.x + 1, hero.y };
    attach(lvl_obj, elsewhere);

    THING *pot = make_potion(P_HEALING, 1);
    pot->o_pos = hero;
    attach(lvl_obj, pot);

    add_pack(nullptr, true);

    CHECK(pack == pot);
    CHECK(pot->l_next == nullptr);
    CHECK(pot->l_prev == nullptr);
    CHECK(inpack == 1);
    CHECK(!in_list(lvl_obj, pot));
    CHECK(in_list(lvl_obj, elsewhere));
    check_pack_integrity();

    detach(lvl_obj, elsewhere);
    discard(elsewhere);
}

/*
 * A nymph stealing from a stack used to free the stack while it was still
 * in the pack (use after free, corrupt inventory).
 */
static void
test_nymph_steals_from_stack()
{
    empty_pack();
    add_pack(make_potion(P_HEALING, 1), true);
    add_pack(make_potion(P_HEALING, 1), true);
    add_pack(make_potion(P_HEALING, 1), true);
    CHECK(pack != nullptr && pack->o_count == 3);
    CHECK(inpack == 3);

    THING *nymph = new_item();
    coord where = { hero.x + 1, hero.y };
    new_monster(nymph, 'N', &where);
    nymph->t_flags |= ISRUN;

    for (int i = 0; i < 10000 && in_list(mlist, nymph); i++)
	attack(nymph);

    CHECK(!in_list(mlist, nymph));	/* she stole something and left */
    CHECK(pack != nullptr);
    if (pack != nullptr)
    {
	CHECK(pack->o_type == POTION);
	CHECK(pack->o_count == 2);
	CHECK(next(pack) == nullptr);
    }
    CHECK(inpack == 2);
    check_pack_integrity();
}

/*
 * Labels ("call" command) used to be a shared malloc()ed char *: renaming
 * a stack freed the label still used by an item split off from it.
 */
static void
test_labels_are_independent()
{
    THING a;
    a.o_label = "first";
    THING b = a;
    a.o_label = "second";
    CHECK(b.o_label == "first");
    CHECK(a.o_label == "second");
}

/*
 * Daemons and fuses for hallucination, levitation and monster detection
 * were not saved; the restore loop also read past the end of d_list.
 */
static void
test_daemon_save_roundtrip()
{
    struct delayed_action saved[MAXDAEMONS] = {};
    saved[0] = { 1, come_down, 0, 100 };
    saved[1] = { 1, land, 0, 20 };
    saved[2] = { 2, visuals, 0, 0 };
    saved[3] = { 1, turn_see_off, 0, 5 };
    saved[4] = { 2, doctor, 0, 0 };

    FILE *f = tmpfile();
    CHECK(f != nullptr);
    if (f == nullptr)
	return;
    CHECK(rs_write_daemons(f, saved, MAXDAEMONS) == 0);
    rewind(f);

    struct delayed_action loaded[MAXDAEMONS] = {};
    CHECK(rs_read_daemons(f, loaded, MAXDAEMONS) == 0);
    fclose(f);

    for (int i = 0; i < MAXDAEMONS; i++)
    {
	CHECK(loaded[i].d_func == saved[i].d_func);
	CHECK(loaded[i].d_type == saved[i].d_type);
	CHECK(loaded[i].d_time == saved[i].d_time);
    }
}

/*
 * Objects with and without labels survive a save/restore.  (An empty
 * label must still consume the count written by rs_write_chars().)
 */
static void
test_object_list_roundtrip()
{
    THING *list = nullptr;
    THING *a = make_potion(P_HEALING, 2);
    THING *b = make_potion(P_CONFUSE, 1);
    b->o_label = "bad stuff";
    THING *c = make_potion(P_BLIND, 1);
    attach(list, c);
    attach(list, b);
    attach(list, a);

    FILE *f = tmpfile();
    CHECK(f != nullptr);
    if (f == nullptr)
	return;
    CHECK(rs_write_object_list(f, list) == 0);
    rewind(f);
    THING *loaded = nullptr;
    CHECK(rs_read_object_list(f, &loaded) == 0);
    fclose(f);

    THING *x = loaded;
    CHECK(x != nullptr && x->o_which == P_HEALING && x->o_count == 2 && x->o_label.empty());
    x = x ? next(x) : nullptr;
    CHECK(x != nullptr && x->o_which == P_CONFUSE && x->o_label == "bad stuff");
    x = x ? next(x) : nullptr;
    CHECK(x != nullptr && x->o_which == P_BLIND && x->o_label.empty());
    CHECK(x == nullptr || next(x) == nullptr);

    free_list(list);
    free_list(loaded);
}

/* A thing in a passage used to be restored as &rooms[-1]. */
static void
test_room_reference_roundtrip()
{
    struct room *in[] = { &rooms[0], &rooms[MAXROOMS - 1], &passages[0],
			  &passages[MAXPASS - 1], nullptr };
    FILE *f = tmpfile();
    CHECK(f != nullptr);
    if (f == nullptr)
	return;
    for (struct room *rp : in)
	rs_write_room_reference(f, rp);
    rewind(f);
    for (struct room *rp : in)
    {
	struct room *out = &rooms[1];
	CHECK(rs_read_room_reference(f, &out) == 0);
	CHECK(out == rp);
    }
    fclose(f);
}

/* ROGUEOPTS parsing used to read past the end of the string. */
static void
test_parse_opts()
{
    char name_only[] = "name";
    parse_opts(name_only);		/* must not crash */

    char opts[] = ",fruit=mango,noterse,jump";
    terse = true;
    jump = false;
    parse_opts(opts);
    CHECK(std::strcmp(fruit, "mango") == 0);
    CHECK(terse == false);
    CHECK(jump == true);
    jump = false;
}

/* The random number generator must not rely on signed overflow. */
static void
test_rng()
{
    seed = 0x7fffffff;
    for (int i = 0; i < 1000; i++)
    {
	int r = rnd(10);
	CHECK(r >= 0 && r < 10);
    }
}

int
main()
{
    start_curses();
    start_game();

    test_pickup_into_empty_pack();
    test_nymph_steals_from_stack();
    test_labels_are_independent();
    test_daemon_save_roundtrip();
    test_object_list_roundtrip();
    test_room_reference_roundtrip();
    test_parse_opts();
    test_rng();

    endwin();
    std::printf("%d checks, %d failures\n", checks, failures);
    return failures == 0 ? 0 : 1;
}
