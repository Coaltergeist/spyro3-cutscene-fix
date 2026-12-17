/* spyro3-spike-cutscene - play "Spike is Born" before Spike's Arena.
 *
 * The boss portal in a homeworld plays its boss's cutscene the first time it
 * is used, then sends Spyro to the fight. Each cutscene has a "seen" byte.
 * Revision 1.0's Spike portal tests the byte of Buzz's cutscene, which is
 * always set by then, so "Spike is Born" never plays. Revision 1.1 tests
 * Spike's own byte; this mod makes the same choice on 1.0.
 *
 * Only the Spike portal's handler is watched. Its code is in three homeworld
 * overlays; when it asks to enter Spike's Arena with the cutscene unseen, the
 * request becomes the one the handler's own cutscene branch makes.
 */
#include <openpete_mod_api.h>
#include <psx_runtime.h>

#if !OPENPETE_GAME_SPYRO3
#error "spyro3-spike-cutscene is for Spyro: Year of the Dragon"
#endif

#define ENTER_LEVEL   0x80054F94u   /* (level, portal moby) */
#define WARP_TO_LEVEL 0x800584BCu   /* (kind, id) */
#define SEEN_SPIKE    0x800715B5u   /* byte, kept in the save */
#define SPIKES_ARENA  27u
#define KIND_CUTSCENE 6u
#define SPIKE_IS_BORN 65u

/* The Spike portal's handler in each overlay that has it. */
static const struct { uint32_t overlay, handler; } portals[] = {
    { 12u, 0x800805A0u },   /* Sunrise Spring */
    { 21u, 0x8008098Cu },   /* Midday Gardens */
    { 30u, 0x8007EB98u },   /* Evening Lake */
};

static const openpete_mod_api_t* api;
static openpete_mod_t*           self;
static int                       in_portal;   /* inside the handler's own call */

/** @brief Mark the calls the Spike portal's handler makes. */
static void on_portal(CPUState* cpu) {
    in_portal = 1;
    api->base(cpu);
    in_portal = 0;
}

/** @brief Play the cutscene instead when the portal enters the fight with it unseen. */
static void on_enter_level(CPUState* cpu) {
    if (!in_portal || cpu->a0 != SPIKES_ARENA || op_read_u8(api, SEEN_SPIKE) != 0) {
        api->base(cpu);
        return;
    }
    api->log(self, OP_MOD_LOG_INFO, "playing \"Spike is Born\" before Spike's Arena");
    op_write_u8(api, SEEN_SPIKE, 1);
    cpu->a0 = KIND_CUTSCENE;
    cpu->a1 = SPIKE_IS_BORN;
    api->call(cpu, WARP_TO_LEVEL);
}

/**
 * @brief Mod entry.
 * @param a The engine table.
 * @param s This mod's handle.
 * @return 0 on success.
 */
int openpete_mod_entry(const openpete_mod_api_t* a, openpete_mod_t* s) {
    api = a;
    self = s;
    for (unsigned i = 0; i < sizeof portals / sizeof portals[0]; i++)
        if (api->override_ovl(self, portals[i].overlay, portals[i].handler, on_portal) != 0)
            return -1;
    return api->override_addr(self, ENTER_LEVEL, on_enter_level);
}
