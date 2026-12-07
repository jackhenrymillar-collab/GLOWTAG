// Made by tools/visualiser/forest/bake.js from the forest mockup. Do not edit by hand.
// X(key, default, label, card, drawing)
#define FOREST_FADERS(X) \
 X(gill, 0.7f, "Gill light", "light", "gill") \
 X(rim, 0.6f, "Rim light", "light", "rim") \
 X(spots, 0.45f, "Spots", "light", "spots") \
 X(cap, 0.25f, "Cap glow", "light", "capglow") \
 X(glow, 0.5f, "Light reach", "light", "glow") \
 X(fglow, 0.5f, "Glow in the mist", "light", "rings") \
 X(ember, 0.5f, "Embers", "light", "ember") \
 X(mglow, 0.5f, "How much", "music", "bars") \
 X(moon, 0.5f, "Moonlight", "air", "stars") \
 X(dark, 0.5f, "Darkness", "air", "dark") \
 X(fog, 0.35f, "Mist", "air", "mist") \
 X(gmist, 0.5f, "Ground mist", "air", "gmist") \
 X(wmist, 0.6f, "Mist over water", "air", "gmist") \
 X(shafts, 0.4f, "God rays", "air", "shafts") \
 X(stars, 0.7f, "Stars", "air", "stars") \
 X(mush, 0.6f, "Mushrooms", "growth", "count") \
 X(size, 0.5f, "Mushroom size", "growth", "size") \
 X(mheight, 0.5f, "Mushroom height", "growth", "mheight") \
 X(sizevar, 0.5f, "Size variety", "growth", "count") \
 X(trees, 0.6f, "Trees", "growth", "tree") \
 X(theight, 0.5f, "Tree height", "growth", "treeh") \
 X(logs, 0.6f, "Logs and stumps", "growth", "rock") \
 X(tmush, 0.5f, "Mushrooms on trees", "growth", "count") \
 X(clog, 0.5f, "Covered logs", "growth", "rock") \
 X(grass, 0.7f, "Grass", "floor", "grass") \
 X(fern, 0.6f, "Ferns", "floor", "fern") \
 X(litter, 0.7f, "Twigs, cones, leaf piles, roots", "floor", "fern") \
 X(dew, 0.5f, "Dew on leaves and grass", "floor", "glit") \
 X(shrub, 0.5f, "Shrubs", "floor", "shrub") \
 X(plants, 0.6f, "Flowers", "floor", "count") \
 X(moss, 0.6f, "Moss", "floor", "moss") \
 X(rocks, 0.5f, "Rocks", "floor", "rock") \
 X(relief, 0.5f, "Bump depth", "floor", "hill") \
 X(wfreq, 0.6f, "How often", "water", "water") \
 X(wmix, 0.5f, "Ponds or creeks", "water", "mix") \
 X(lily, 0.7f, "Lilies", "water", "lily") \
 X(fire, 0.6f, "Fireflies over water", "water", "glit") \
 X(refl, 0.8f, "Reflections", "water", "refl") \
 X(rip, 0.35f, "Ripples", "water", "rip") \
 X(wglow, 0.4f, "Water glow", "water", "rings") \
 X(lantern, 0.5f, "Lanterns", "water", "glow") \
 X(ggrass, 0.4f, "Glowing grass", "glow", "grass") \
 X(gflower, 0.5f, "Glowing flowers", "glow", "count") \
 X(roots, 0.5f, "Glowing roots", "glow", "bend") \
 X(ivyd, 0.55f, "Ivy on trees", "glow", "tree") \
 X(ivy, 0.5f, "Ivy glow", "glow", "glow") \
 X(vines, 0.5f, "Hanging vines", "glow", "vine") \
 X(vinecol, 0.0f, "Vine lights: amber to colour", "glow", "hue") \
 X(plen, 0.4f, "Place length", "places", "speed") \
 X(ptheme, 0.7f, "Place colours (0 is off)", "places", "hue") \
 X(wbig, 0.5f, "Large waters", "water", "water") \
 X(fish, 0.6f, "Glowing fish in lakes", "water", "glow") \
 X(lm, 0.5f, "Landmarks", "places", "count") \
 X(canopy, 0.35f, "Canopy", "air", "tree") \
 X(pbs, 0.35f, "Breathe speed", "pulse", "speed") \
 X(pbd, 0.5f, "Breathe depth", "pulse", "dark") \
 X(pdim, 0.12f, "Dimmed level", "pulse", "dark") \
 X(pspd, 0.4f, "Shockwave speed", "pulse", "rings") \
 X(ptail, 0.5f, "Afterglow", "pulse", "glow") \
 X(bfly, 0.6f, "Butterflies", "life", "fly") \
 X(life, 0.6f, "Frogs, dragonflies, bats", "life", "fly") \
 X(leaves, 0.5f, "Falling leaves", "life", "count") \
 X(walk, 1.0f, "Boardwalks and stepping stones", "places", "speed") \
 X(boughs, 0.6f, "Boughs over the path", "places", "tree") \
 X(back, 0.6f, "Far backdrop", "places", "glow") \
 X(moth, 0.6f, "Moths", "life", "fly") \
 X(flies, 0.6f, "Fireflies", "life", "glit") \
 X(bloom, 0.35f, "Haze glow", "lens", "rings") \
 X(dof, 0.3f, "Soft focus", "lens", "dotsz") \
 X(spores, 0.5f, "Spores", "lens", "dots") \
 X(sporesz, 0.4f, "Spore size", "lens", "dotsz") \
 X(sporedrift, 0.35f, "Drift", "lens", "drift") \
 X(hills, 0.45f, "Hills", "walk", "hill") \
 X(mounds, 0.6f, "Mounds and hollows", "walk", "moss") \
 X(wind, 0.5f, "Winding path", "walk", "bend") \
 X(speed, 0.3f, "Speed", "walk", "speed") \
 X(eye, 0.45f, "Eye height", "walk", "eye") \
 X(tilt, 0.5f, "Look up", "walk", "tilt") \
 X(sway, 0.4f, "Sway", "walk", "sway") \
 X(bob, 0.25f, "Footsteps", "walk", "bob") \
 X(music, 0.6f, "With music", "music", "bars") \
 X(mhit, 0.4f, "Hits send a wave", "music", "rings") \
 X(mlunge, 0.35f, "Hits push forward", "music", "speed") \
 X(mhigh, 0.5f, "Highs sparkle", "music", "glit") \
 X(mmid, 0.5f, "Mids sway", "music", "sway") \
 X(mloud, 0.4f, "Loudness walks faster", "music", "speed") \
 X(hue, 0.5f, "Hue", "colour", "hue") \
 X(spread, 0.6f, "Colour range", "colour", "spread") \
 X(sat, 0.85f, "Saturation", "colour", "sat") \
 X(hdrift, 0.0f, "Hue drift", "colour", "drift") \
 X(mcol, 0.3f, "Colour on hits", "colour", "rings") \
 X(capw0, 0.5f, "Domes", "growth", "mush") \
 X(capw1, 0.5f, "Flats", "growth", "mush") \
 X(capw2, 0.5f, "Cones", "growth", "mush") \
 X(capw3, 0.5f, "Parasols", "growth", "mush") \
 X(capw4, 0.5f, "Funnels", "growth", "mush") \
 X(capw5, 0.5f, "Bells", "growth", "mush") \
 X(capw6, 0.5f, "Puffballs", "growth", "mush") \
 X(capw7, 0.5f, "Morels", "growth", "mush") \
 X(dens, 0.75f, "Density of everything", "growth", "count") \
 X(cmist, 0.0f, "Cloud mist", "air", "gmist") \
 X(sharp, 0.5f, "Sharpness", "lens", "size")

#ifdef FOREST_TABLES
static const LookDef LOOKS[] = {
 { "night", "deep blue night: moonlight through the trees, caps lit at the rim and gills", { 0.5f, 0.66f, 1.0f }, 1.5f, false, { 0.004f, 0.008f, 0.022f }, { 0.02f, 0.045f, 0.09f }, { 0.02f, 0.034f, 0.062f }, { 0.006f, 0.008f, 0.01f }, { 0.03f, 0.06f, 0.11f }, { 0.012f, 0.026f, 0.055f }, { 0.5f, 0.68f, 1.0f }, 0.85f, 1.45f, 0.56f, 0.0f, 1.0f },
 { "fairy", "soft glowing caps in violet mist", { 0.8f, 0.6f, 1.0f }, 1.3f, false, { 0.02f, 0.01f, 0.05f }, { 0.09f, 0.05f, 0.14f }, { 0.06f, 0.04f, 0.1f }, { 0.015f, 0.01f, 0.02f }, { 0.11f, 0.07f, 0.17f }, { 0.05f, 0.03f, 0.1f }, { 0.9f, 0.7f, 1.0f }, 0.1f, 1.3f, 0.8f, 0.0f, 1.0f },
 { "dusk", "warm rose mist with the last light coming low through the trunks", { 1.0f, 0.55f, 0.3f }, 2.4f, true, { 0.05f, 0.04f, 0.1f }, { 0.5f, 0.2f, 0.14f }, { 0.12f, 0.07f, 0.09f }, { 0.03f, 0.018f, 0.015f }, { 0.3f, 0.14f, 0.11f }, { 0.2f, 0.08f, 0.09f }, { 1.0f, 0.6f, 0.35f }, 0.45f, 1.1f, 0.93f, 0.0f, 1.0f },
 { "blacklight", "near black, only the lit parts show, colours pushed hard", { 0.4f, 0.3f, 1.0f }, 0.6f, false, { 0.002f, 0.001f, 0.008f }, { 0.01f, 0.004f, 0.03f }, { 0.008f, 0.004f, 0.02f }, { 0.002f, 0.001f, 0.004f }, { 0.02f, 0.008f, 0.05f }, { 0.006f, 0.002f, 0.02f }, { 0.5f, 0.3f, 1.0f }, 0.6f, 1.5f, 0.75f, 0.0f, 2.2f },
 { "neon", "every edge traced in neon light", { 0.5f, 0.7f, 1.0f }, 0.6f, false, { 0.002f, 0.004f, 0.012f }, { 0.008f, 0.02f, 0.04f }, { 0.006f, 0.01f, 0.02f }, { 0.002f, 0.003f, 0.004f }, { 0.012f, 0.03f, 0.05f }, { 0.004f, 0.01f, 0.02f }, { 0.4f, 0.8f, 1.0f }, 0.8f, 1.4f, 0.52f, 1.0f, 1.0f } };
static const float LOOK_V[][102] = {
 { 0.7f, 0.6f, 0.45f, 0.25f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.35f, 0.5f, 0.6f, 0.4f, 0.7f, 0.6f, 0.5f, 0.5f, 0.5f, 0.6f, 0.5f, 0.6f, 0.5f, 0.5f, 0.7f, 0.6f, 0.7f, 0.5f, 0.5f, 0.6f, 0.6f, 0.5f, 0.5f, 0.6f, 0.5f, 0.7f, 0.6f, 0.8f, 0.35f, 0.4f, 0.5f, 0.4f, 0.5f, 0.5f, 0.55f, 0.5f, 0.5f, 0.0f, 0.4f, 0.7f, 0.5f, 0.6f, 0.5f, 0.35f, 0.35f, 0.5f, 0.12f, 0.4f, 0.5f, 0.6f, 0.6f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0.6f, 0.35f, 0.3f, 0.5f, 0.4f, 0.35f, 0.45f, 0.6f, 0.5f, 0.3f, 0.45f, 0.5f, 0.4f, 0.25f, 0.6f, 0.4f, 0.35f, 0.5f, 0.5f, 0.4f, 0.5f, 0.6f, 0.85f, 0.0f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f, 0.0f, 0.5f },
 { 0.6f, 0.35f, 0.7f, 0.7f, 0.5f, 0.8f, 0.5f, 0.5f, 0.5f, 0.35f, 0.5f, 0.6f, 0.6f, 0.4f, 0.3f, 0.6f, 0.5f, 0.5f, 0.5f, 0.6f, 0.5f, 0.6f, 0.5f, 0.5f, 0.7f, 0.6f, 0.7f, 0.5f, 0.5f, 0.6f, 0.6f, 0.5f, 0.5f, 0.6f, 0.5f, 0.7f, 0.6f, 0.8f, 0.35f, 0.4f, 0.5f, 0.4f, 0.5f, 0.5f, 0.55f, 0.5f, 0.5f, 0.0f, 0.4f, 0.7f, 0.5f, 0.6f, 0.5f, 0.35f, 0.35f, 0.5f, 0.12f, 0.4f, 0.5f, 0.6f, 0.6f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.3f, 0.5f, 0.4f, 0.35f, 0.45f, 0.6f, 0.5f, 0.3f, 0.45f, 0.5f, 0.4f, 0.25f, 0.6f, 0.4f, 0.35f, 0.5f, 0.5f, 0.4f, 0.5f, 0.5f, 0.7f, 0.0f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f, 0.0f, 0.5f },
 { 0.7f, 0.5f, 0.5f, 0.4f, 0.5f, 0.5f, 0.5f, 0.5f, 0.7f, 0.2f, 0.5f, 0.7f, 0.6f, 0.6f, 0.1f, 0.6f, 0.5f, 0.5f, 0.5f, 0.6f, 0.5f, 0.6f, 0.5f, 0.5f, 0.7f, 0.6f, 0.7f, 0.5f, 0.5f, 0.6f, 0.6f, 0.5f, 0.5f, 0.6f, 0.5f, 0.7f, 0.6f, 0.8f, 0.35f, 0.4f, 0.5f, 0.4f, 0.5f, 0.5f, 0.55f, 0.5f, 0.5f, 0.0f, 0.4f, 0.7f, 0.5f, 0.6f, 0.5f, 0.35f, 0.35f, 0.5f, 0.12f, 0.4f, 0.5f, 0.6f, 0.6f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0.6f, 0.45f, 0.3f, 0.5f, 0.4f, 0.35f, 0.45f, 0.6f, 0.5f, 0.3f, 0.45f, 0.5f, 0.4f, 0.25f, 0.6f, 0.4f, 0.35f, 0.5f, 0.5f, 0.4f, 0.5f, 0.4f, 0.75f, 0.0f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f, 0.0f, 0.5f },
 { 0.7f, 0.6f, 0.9f, 0.4f, 0.5f, 0.7f, 0.5f, 0.5f, 0.15f, 0.92f, 0.2f, 0.3f, 0.6f, 0.1f, 0.4f, 0.6f, 0.5f, 0.5f, 0.5f, 0.6f, 0.5f, 0.6f, 0.5f, 0.5f, 0.7f, 0.6f, 0.7f, 0.5f, 0.5f, 0.6f, 0.6f, 0.5f, 0.5f, 0.6f, 0.5f, 0.7f, 0.6f, 0.8f, 0.35f, 0.4f, 0.5f, 0.4f, 0.5f, 0.5f, 0.55f, 0.5f, 0.5f, 0.0f, 0.4f, 0.7f, 0.5f, 0.6f, 0.5f, 0.35f, 0.35f, 0.5f, 0.12f, 0.4f, 0.5f, 0.6f, 0.6f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.3f, 0.5f, 0.4f, 0.35f, 0.45f, 0.6f, 0.5f, 0.3f, 0.45f, 0.5f, 0.4f, 0.25f, 0.6f, 0.4f, 0.35f, 0.5f, 0.5f, 0.4f, 0.5f, 0.85f, 1.0f, 0.0f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f, 0.0f, 0.5f },
 { 0.7f, 0.6f, 0.45f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.2f, 0.85f, 0.25f, 0.2f, 0.6f, 0.15f, 0.5f, 0.6f, 0.5f, 0.5f, 0.5f, 0.6f, 0.5f, 0.6f, 0.5f, 0.5f, 0.7f, 0.6f, 0.7f, 0.5f, 0.5f, 0.6f, 0.6f, 0.5f, 0.5f, 0.6f, 0.5f, 0.7f, 0.6f, 0.8f, 0.35f, 0.4f, 0.5f, 0.4f, 0.5f, 0.5f, 0.55f, 0.5f, 0.5f, 0.0f, 0.4f, 0.7f, 0.5f, 0.6f, 0.5f, 0.35f, 0.35f, 0.5f, 0.12f, 0.4f, 0.5f, 0.6f, 0.6f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f, 0.3f, 0.5f, 0.4f, 0.35f, 0.45f, 0.6f, 0.5f, 0.3f, 0.45f, 0.5f, 0.4f, 0.25f, 0.6f, 0.4f, 0.35f, 0.5f, 0.5f, 0.4f, 0.5f, 0.6f, 0.95f, 0.0f, 0.3f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f, 0.0f, 0.5f } };
static const FormDef FORMS[] = {
 { "grove", "a mix of big mushrooms, trees and undergrowth", { 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f } },
 { "woods", "tall trees close together, small things lit at their feet", { 0.45f, 1.7f, 0.75f, 1.1f, -0.1f, 1.0f } },
 { "meadow", "open ground full of flowers, grass and little mushrooms", { 0.5f, 0.22f, 0.55f, 1.6f, -0.1f, 0.6f } },
 { "giants", "huge caps overhead, you walk between the stems", { 1.5f, 0.3f, 1.9f, 0.7f, 0.0f, 0.8f } },
 { "marsh", "pools of still water between the mounds, mirroring the lights", { 0.8f, 0.6f, 0.9f, 0.9f, 0.5f, 0.7f } },
 { "enchanted", "a fairy tale walk: mushrooms line the path, past old ruins, root tunnels and clear steaming springs", { 1.25f, 0.9f, 1.05f, 1.3f, 0.0f, 0.8f } } };
static const Quality QLV[] = {
 { 0.6f, false, true, 4, 0.0f, 0.0f, 0.0f, 18.0f, 14.0f },
 { 0.8f, true, true, 3, 0.8f, 8.0f, 0.0f, 28.0f, 20.0f },
 { 1.0f, true, true, 2, 1.0f, 12.0f, 5.0f, 40.0f, 28.0f },
 { 1.25f, true, true, 1, 1.0f, 20.0f, 10.0f, 56.0f, 40.0f } };
#endif
