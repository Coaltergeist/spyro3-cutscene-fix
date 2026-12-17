# Spyro 3: Spike is Born Cutscene

For [OpenPete](https://openpete.com/) and Spyro: Year of the Dragon.

The original 1.0 release never plays the cutscene "Spike is Born" during the
story, although it is complete on the disc. This mod plays it where the later
1.1 release does: right before the Spike's Arena boss fight.

## Install

Put the zip, or the extracted `spyro3-spike-cutscene` folder, in OpenPete's
`mods` folder. No other files or discs are needed.

The cutscene plays once per save, the first time you use the boss portal in
Midday Gardens to enter Spike's Arena. Saves from before the mod work too, as
long as you have not yet beaten Spike. OpenPete may warn about a different
set of mods when it loads such a save; that is expected.

## What was wrong

Each boss portal checks whether its boss's cutscene has been seen, and plays
it if not. In 1.0, Spike's portal checks the flag for Buzz's cutscene
(`0x800715B4`) instead of its own (`0x800715B5`). Buzz always comes first, so
the game always thinks the cutscene has been seen. The 1.1 release checks the
right flag, and this mod makes the same choice.

## Credits

The unused cutscene is documented by
[The Cutting Room Floor](https://tcrf.net/). MIT licence, see `LICENSE`. Not
affiliated with or endorsed by OpenPete, Sony, Insomniac Games or Activision.
