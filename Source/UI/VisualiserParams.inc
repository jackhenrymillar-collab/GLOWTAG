// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.
// X (name, default, label, format): the faders.   Y (name, default): the word choices.
#define VIS_FADERS(X) \
    X (react, .55f, "Sensitivity", pct) \
    X (pulse, .4f, "Pulse", pct) \
    X (stir, .5f, "Stir", pct) \
    X (flash, .5f, "Flash", pct) \
    X (speed, .45f, "Speed", pct) \
    X (swirl, .55f, "Swirl", pct) \
    X (drops, .5f, "Ink", pct) \
    X (fade, .6f, "Hold", pct) \
    X (hue, .69f, "Hue", hue) \
    X (tint, .45f, "Tint", pct) \
    X (trails, .55f, "Trails", pct) \
    X (spin, .5f, "Spin", pct) \
    X (idle, 0.0f, "Idle spin", pct) \
    X (psy, 0.0f, "Psychedelic", pct) \
    X (trip, 0.0f, "Trip", pct) \
    X (seg, .34f, "Segments", seg) \
    X (depth, 0.0f, "Depth", pct) \
    X (scale, .4f, "Scale", pct) \
    X (idetail, .3f, "Detail", pct) \
    X (chaos, .3f, "Chaos", pct) \
    X (vort, .35f, "Vortices", vort) \
    X (sym, .4f, "Symmetry", sym) \
    X (detail, .45f, "Detail", pct) \
    X (zoom, .5f, "Zoom", pct) \
    X (spacing, .45f, "Spacing", pct) \
    X (twist, .35f, "Twist", pct) \
    X (stars, .5f, "Stars", pct) \
    X (thue, .52f, "Hue", hue) \
    X (ttint, .5f, "Tint", pct) \
    X (tpsy, 0.0f, "Psychedelic", pct) \
    X (ttrip, 0.0f, "Trip", pct) \
    X (ttrails, .45f, "Trails", pct) \
    X (tspin, .5f, "Spin", pct) \
    X (tidle, .12f, "Idle spin", pct) \
    X (tdepth, 0.0f, "Depth", pct) \
    X (bend, .3f, "Bend", pct) \
    X (lsize, .5f, "Size", pct) \
    X (lcount, .5f, "Blobs", cnt) \
    X (lwob, .5f, "Wobble", pct) \
    X (lflow, .45f, "Flow", pct) \
    X (ldrops, .5f, "Droplets", pct) \
    X (lswell, .5f, "Swell", pct) \
    X (ldepth, .35f, "Depth", pct) \
    X (lhue, .86f, "Hue", hue) \
    X (ltint, .45f, "Tint", pct) \
    X (lpsy, .2f, "Psychedelic", pct) \
    X (ltrails, .5f, "Trails", pct) \
    X (lspin, .4f, "Spin", pct) \
    X (lidle, 0.0f, "Idle spin", pct) \
    X (sgrain, .5f, "Grain", pct) \
    X (scomp, .6f, "Complexity", pct) \
    X (ssharp, .5f, "Sharpness", pct) \
    X (sscatter, .5f, "Scatter", pct) \
    X (schange, .67f, "Change", pct) \
    X (shue, .1f, "Hue", hue) \
    X (stint, .45f, "Tint", pct) \
    X (spsy, 0.0f, "Psychedelic", pct) \
    X (strails, .35f, "Trails", pct) \
    X (sspin, .4f, "Spin", pct) \
    X (sidle, .05f, "Idle spin", pct) \
    X (bspeed, .5f, "Growth", pct) \
    X (bcover, .4f, "Cover", pct) \
    X (bseeds, .5f, "Seeds", pct) \
    X (bfresh, .8f, "Fade", pct) \
    X (bhue, .45f, "Hue", hue) \
    X (btint, .45f, "Tint", pct) \
    X (bpsy, 0.0f, "Psychedelic", pct) \
    X (btrails, .3f, "Trails", pct) \
    X (bspin, .3f, "Spin", pct) \
    X (bidle, 0.0f, "Idle spin", pct) \
    X (back, .55f, "Backdrop", pct) \
    X (gate, .5f, "Loudest lows", pct) \
    X (nudge, .5f, "Sync nudge", ms) \
    X (marble, 0.0f, "Marble", pct) \
    X (bleed, 0.0f, "Bleed", pct) \
    X (breathe, 0.0f, "Breathe", pct) \
    X (lheat, 0.0f, "Heat", pct) \
    X (lmerge, .5f, "Merge", pct) \
    X (lshim, 0.0f, "Shimmer", pct) \
    X (sdens, .5f, "Density", pct) \
    X (sdrift, 0.0f, "Drift", pct) \
    X (sres, 0.0f, "Resonance", pct) \
    X (bbranch, .5f, "Branching", pct) \
    X (brings, 0.0f, "Rings", pct) \
    X (bhalo, 0.0f, "Halo", pct) \
    X (tgate, 0.0f, "Transients", pct) \
    X (lgate, 0.0f, "Low", pct) \
    X (mgate, 0.0f, "Mid", pct) \
    X (hgate, 0.0f, "High", pct) \
    X (kseg, .34f, "Segments", seg) \
    X (ksize, .5f, "Shards", pct) \
    X (kjag, .7f, "Shatter", pct) \
    X (klead, .4f, "Lead", pct) \
    X (ktumble, .45f, "Tumble", pct) \
    X (klight, .6f, "Light", pct) \
    X (kfrost, .45f, "Frost", pct) \
    X (kspark, .2f, "Sparkle", pct) \
    X (khue, .58f, "Hue", hue) \
    X (ktint, .45f, "Tint", pct) \
    X (kpsy, 0.0f, "Psychedelic", pct) \
    X (ktrails, 0.0f, "Trails", pct) \
    X (kspin, .35f, "Spin", pct) \
    X (kidle, .06f, "Idle spin", pct) \
    X (kbreathe, .15f, "Breathe", pct) \
    X (kswell, .4f, "Swell", pct) \
    X (kwash, .45f, "Colour wash", pct) \
    X (kripple, .35f, "Ripple", pct) \
    X (kpsway, .25f, "Sway", pct) \
    X (kplfo, 0.0f, "LFO", pct) \
    X (kprate, .5f, "LFO rate", lfo) \
    X (ktwist, 0.0f, "Twist", pct) \
    X (kbulge, 0.0f, "Bulge", pct) \
    X (klayer, 0.0f, "Layers", pct) \
    X (zspeed, .4f, "Zoom", pct) \
    X (zlunge, .45f, "Lunge", pct) \
    X (zpetals, .5f, "Petals", cnt) \
    X (ztwist, .3f, "Twist", pct) \
    X (zpoint, .5f, "Point", pct) \
    X (zopen, .5f, "Open", pct) \
    X (zlight, .6f, "Light", pct) \
    X (zfrost, .45f, "Frost", pct) \
    X (zlead, .4f, "Lead", pct) \
    X (zhue, .72f, "Hue", hue) \
    X (ztint, .5f, "Tint", pct) \
    X (zpsy, 0.0f, "Psychedelic", pct) \
    X (zplfo, 0.0f, "LFO", pct) \
    X (zprate, .5f, "LFO rate", lfo) \
    X (zpsway, .25f, "Sway", pct) \
    X (zwash, .45f, "Colour wash", pct) \
    X (ztrails, 0.0f, "Trails", pct) \
    X (zspin, .2f, "Spin", pct) \
    X (zidle, .04f, "Idle spin", pct) \
    X (psize, .5f, "Size", pct) \
    X (pamt, .5f, "Amount", pct) \
    X (pvis, .85f, "Picture", pct) \
    X (phaze, .3f, "Haze", pct) \
    X (psmoke, .45f, "Smoke", pct) \
    X (pfeed, .6f, "Feed", pct) \
    X (ppuff, .5f, "Puff", pct) \
    X (prise, .45f, "Rise", pct) \
    X (pswirl, .45f, "Swirl", pct) \
    X (pwisp, .4f, "Wisps", pct) \
    X (pwind, .2f, "Wind", pct) \
    X (phang, .6f, "Hang", pct) \
    X (phue, .72f, "Hue", hue) \
    X (ptint, .5f, "Tint", pct) \
    X (ppsy, 0.0f, "Psychedelic", pct) \
    X (pplfo, 0.0f, "LFO", pct) \
    X (pprate, .5f, "LFO rate", lfo) \
    X (ppsway, 0.0f, "Sway", pct) \
    X (pash, .2f, "Ash", pct) \
    X (ptrails, 0.0f, "Trails", pct) \
    X (pspin, 0.0f, "Spin", pct) \
    X (pidle, 0.0f, "Idle spin", pct) \
    X (poff, .5f, "Offset", pct) \
    X (pdent, .5f, "Depth", pct) \
    X (preach, .25f, "Reach", pct) \
    X (vpix, .22f, "Pixels", pct) \
    X (vdet, .45f, "Detail", pct) \
    X (vsize, .55f, "Size", pct) \
    X (vbend, .4f, "Bend", pct) \
    X (vcurve, .55f, "Curve", pct) \
    X (vscan, .6f, "Scanlines", pct) \
    X (vmask, .55f, "Mask", pct) \
    X (vglow, .45f, "Glow", pct) \
    X (vglass, .4f, "Glass", pct) \
    X (vbleed, .3f, "Bleed", pct) \
    X (vghost, .12f, "Ghost", pct) \
    X (vsnow, .06f, "Snow", pct) \
    X (vhue, .38f, "Hue", hue) \
    X (vtint, .5f, "Tint", pct) \
    X (vpsy, 0.0f, "Psychedelic", pct) \
    X (vplfo, 0.0f, "LFO", pct) \
    X (vprate, .5f, "LFO rate", lfo) \
    X (vpsway, 0.0f, "Sway", pct) \
    X (vwash, .4f, "Colour wash", pct) \
    X (vtrails, .45f, "Afterglow", pct) \
    X (vroll, .25f, "Roll", pct) \
    X (vdrift, .35f, "Drift", pct) \
    X (vhold, 0.0f, "Hold", pct) \
    X (vsync, .35f, "Wobble", pct) \
    X (vtear, .4f, "Tear", pct) \
    X (vfold, .3f, "Fold", pct) \
    X (vsmear, .18f, "Smear", pct) \
    X (vtrack, .3f, "Tracking", pct) \
    X (vsteps, .6f, "Steps", pct) \
    X (vstk, .55f, "Streaks", pct) \
    X (vrain, .5f, "Rainbow", pct) \
    X (vnoise, .3f, "Noise", pct) \
    X (vjit, .35f, "Jitter", pct) \
    X (vhead, .5f, "Head", pct) \
    X (vzone, .3f, "Zones", pct) \
    X (vvary, .4f, "Vary", pct) \
    X (vmelt, .4f, "Melt", pct) \
    X (vhook, .4f, "Hooks", pct) \
    X (vbars, .25f, "Bars", pct) \
    X (voften, .35f, "Often", pct) \
    X (vsplit, .25f, "Split", pct) \
    X (vstreak, .2f, "Streak", pct) \
    X (vscram, .15f, "Scramble", pct) \
    X (vburn, 0.0f, "Burn", pct) \
    X (vkey, 0.0f, "Key", pct) \
    X (vchroma, .35f, "Chroma", pct) \
    X (vage, .2f, "Tape age", pct) \
    X (vsig, 0.0f, "Weak signal", pct) \
    X (vlock, .3f, "Sync loss", pct) \
    X (vpull, .3f, "Pull", pct) \
    X (vlace, .3f, "Interlace", pct) \
    X (vring, .25f, "Ring", pct) \
    X (vflag, .35f, "Flag", pct) \
    X (vpink, .35f, "Pink", pct) \
    X (vdwell, .5f, "Dwell", pct) \
    X (vslew, .3f, "Slew", pct) \
    X (vgrid, .35f, "Grid", pct) \
    X (vevo, .5f, "Evolve", pct) \
    X (vdetune, .3f, "Detune", pct) \
    X (vclog, .15f, "Head clog", pct) \
    X (vclock, .1f, "Colour lock", pct) \
    X (vhum, .15f, "Hum bars", pct) \
    X (vshut, .2f, "Shuttle", pct) \
    X (iplfo, 0.0f, "LFO", pct) \
    X (iprate, .5f, "LFO rate", lfo) \
    X (ipsway, 0.0f, "Sway", pct) \
    X (iwash, .3f, "Colour wash", pct) \
    X (ihitk, .5f, "Force", pct) \
    X (idry, 0.0f, "Dry edge", pct) \
    X (ipig, 0.0f, "Pigment", pct) \
    X (iwhirl, .25f, "Whirl", pct) \
    X (imorph, .25f, "Morph", pct) \
    X (ilows, .5f, "Lows move it", pct) \
    X (lplfo, 0.0f, "LFO", pct) \
    X (lprate, .5f, "LFO rate", lfo) \
    X (lpsway, 0.0f, "Sway", pct) \
    X (lwash, .3f, "Colour wash", pct) \
    X (lhitk, .5f, "Force", pct) \
    X (lthick, .5f, "Thickness", pct) \
    X (lstr, .5f, "Stretch", pct) \
    X (bplfo, 0.0f, "LFO", pct) \
    X (bprate, .5f, "LFO rate", lfo) \
    X (bpsway, 0.0f, "Sway", pct) \
    X (bwash, .3f, "Colour wash", pct) \
    X (bhitk, .5f, "Force", pct) \
    X (bage, .35f, "Age", pct) \
    X (bwither, .3f, "Wither", pct) \
    X (blean, 0.0f, "Lean", pct) \
    X (bsap, .3f, "Sap", pct) \
    X (whue, 0.193f, "Hue", hue) \
    X (wtint, 0.85f, "Tint", pct) \
    X (wpsy, 0.49f, "Psychedelic", pct) \
    X (wspin, 0.0f, "Spin", pct) \
    X (widle, 0.279f, "Idle spin", pct) \
    X (wweight, 0.77f, "Weight", pct) \
    X (wcurl, 0.871f, "Curl", pct) \
    X (wthick, 0.866f, "Thickness", pct) \
    X (wtendril, 0.3f, "Tendrils", pct) \
    X (wbillow, 1.0f, "Billow", pct) \
    X (wcurrent, 0.711f, "Current", pct) \
    X (wturb, 0.905f, "Turbulence", pct) \
    X (wink, 0.983f, "Ink", pct) \
    X (wdrop, 1.0f, "Drop size", pct) \
    X (wspread, 0.946f, "Spread", pct) \
    X (wkick, 0.788f, "Kick", pct) \
    X (wfeather, 0.79f, "Feather", pct) \
    X (wdissolve, 0.095f, "Dissolve", pct) \
    X (wscale, 0.96f, "Swirl size", pct) \
    X (wlight, 0.306f, "Steady glow", pct) \
    X (wopen, 1.0f, "Music glow", pct) \
    X (wswell, 0.429f, "Attack", pct) \
    X (wlinger, 0.38f, "Release", pct) \
    X (wsway, 1.0f, "Sway", pct) \
    X (wflick, 0.152f, "Flicker", pct) \
    X (wlhue, 0.0f, "Glow hue", hue) \
    X (wltint, 0.0f, "Glow colour", pct) \
    X (wfill, 0.026f, "Fill", pct) \
    X (wbeam, 0.102f, "Beam", pct) \
    X (wlx, 0.536f, "Light", pct) \
    X (wly, 0.511f, "Light", pct) \
    X (wdark, 0.626f, "Darkness", pct) \
    X (wshadow, 0.826f, "Shadow", pct) \
    X (wsoft, 0.0f, "Softness", pct) \
    X (wshaft, 0.84f, "Shafts", pct) \
    X (whaze, 0.473f, "Haze", pct) \
    X (wrim, 0.812f, "Rim", pct) \
    X (wglowin, 0.1f, "Inner glow", pct) \
    X (wsheen, 0.385f, "Sheen", pct) \
    X (wgsize, 0.5f, "Gobo size", pct) \
    X (wcontr, 0.813f, "Contrast", pct) \
    X (wpieces, 0.165f, "Pieces", mp) \
    X (wmang, 0.41f, "Angle", deg) \
    X (wmx, 0.486f, "Centre", pct) \
    X (wmy, 0.437f, "Centre", pct) \
    X (wseam, 0.845f, "Seam", pct) \
    X (wlines, 0.0f, "Lines", pct) \
    X (wbend, 0.0f, "Bend", pct) \
    X (wmturn, 0.0f, "Turn", pct) \
    X (wmlows, 0.0f, "Lows twist it", pct) \
    X (wmdrift, 0.0f, "Wander", pct) \
    X (wnest, 0.0f, "Nest", pct) \
    X (wlook, 0.819f, "Look in", pct) \
    X (wzoom, 0.0f, "Zoom", pct) \
    X (wblend, 0.836f, "Blend", pct) \
    X (wbleed, 0.454f, "Bleed", pct) \
    X (wdrift, 0.0f, "Hue drift", pct) \
    X (wcdir, .25f, "Direction", dir) \
    X (wcsway, .6f, "Meander", pct) \
    X (wwhirl, 0.0f, "Whirlpool", pct) \
    X (wshear, 0.0f, "Shear", pct) \
    X (wpace, 1.0f, "Pace", pct) \
    X (wsrate, .4f, "How often", pct) \
    X (wssize, .4f, "Plume size", pct) \
    X (wspush, .5f, "Push", pct) \
    X (wslen, .4f, "Plume length", pct) \
    X (waiml, .25f, "Lows go", dir) \
    X (waimm, .125f, "Mids go", dir) \
    X (waimh, 0.0f, "Highs go", dir) \
    X (waims, .15f, "Aim spread", pct) \
    X (wplit, .5f, "Plume light", pct) \
    X (wplmus, .7f, "With music", pct) \
    X (wpsz, .6f, "Size", pct) \
    X (wphold, .5f, "Hold", pct) \
    X (wpshow, 1.0f, "Picture", pct) \
    X (wplift, .5f, "Lift", pct) \
    X (wpmus, .4f, "With music", pct) \
    X (wpglow, .35f, "Outline", pct) \
    X (wpback, .4f, "Backlight", pct) \
    X (wpshad, .5f, "Shadow", pct) \
    X (wpflash, .5f, "Flash", pct) \
    X (wpreach, .5f, "Reach", pct) \
    X (wlhold, 0.0f, "Hold", pct) \
    X (wspill, 0.983f, "Spill", pct) \
    X (wdepth, 0.1f, "Depth", pct) \
    X (wheat, 0.693f, "Heat", pct) \
    X (wgdet, 0.12f, "Detail", pct) \
    X (wtravel, 1.0f, "Travel", pct) \
    X (wout, 0.637f, "Outside light", pct) \
    X (wtrails, 0.0f, "Trails", pct) \
    X (wtdrift, 0.793f, "Drift", pct) \
    X (wtshift, 0.0f, "Colour shift", pct) \
    X (vvspeed, .5f, "Speed", rate) \
    X (vvbright, .6f, "Brightness", pct) \
    X (vvtint, .2f, "Theme colour", pct) \
    X (vvpump, .35f, "With music", pct) \
    X (vvjump, 0.0f, "Jumps", pct) \
    X (f_gill, 0.7f, "Gill light", pct) \
    X (f_rim, 0.6f, "Rim light", pct) \
    X (f_spots, 0.45f, "Spots", pct) \
    X (f_cap, 0.25f, "Cap glow", pct) \
    X (f_glow, 0.5f, "Light reach", pct) \
    X (f_fglow, 0.5f, "Glow in the mist", pct) \
    X (f_ember, 0.5f, "Embers", pct) \
    X (f_mglow, 0.5f, "How much", pct) \
    X (f_moon, 0.5f, "Moonlight", pct) \
    X (f_dark, 0.5f, "Darkness", pct) \
    X (f_fog, 0.35f, "Mist", pct) \
    X (f_gmist, 0.5f, "Ground mist", pct) \
    X (f_wmist, 0.6f, "Mist over water", pct) \
    X (f_shafts, 0.4f, "God rays", pct) \
    X (f_stars, 0.7f, "Stars", pct) \
    X (f_mush, 0.6f, "Mushrooms", pct) \
    X (f_size, 0.5f, "Mushroom size", pct) \
    X (f_mheight, 0.5f, "Mushroom height", pct) \
    X (f_sizevar, 0.5f, "Size variety", pct) \
    X (f_trees, 0.6f, "Trees", pct) \
    X (f_theight, 0.5f, "Tree height", pct) \
    X (f_logs, 0.6f, "Logs and stumps", pct) \
    X (f_tmush, 0.5f, "Mushrooms on trees", pct) \
    X (f_clog, 0.5f, "Covered logs", pct) \
    X (f_grass, 0.7f, "Grass", pct) \
    X (f_fern, 0.6f, "Ferns", pct) \
    X (f_litter, 0.7f, "Twigs, cones, leaf piles, roots", pct) \
    X (f_dew, 0.5f, "Dew on leaves and grass", pct) \
    X (f_shrub, 0.5f, "Shrubs", pct) \
    X (f_plants, 0.6f, "Flowers", pct) \
    X (f_moss, 0.6f, "Moss", pct) \
    X (f_rocks, 0.5f, "Rocks", pct) \
    X (f_relief, 0.5f, "Bump depth", pct) \
    X (f_wfreq, 0.6f, "How often", pct) \
    X (f_wmix, 0.5f, "Ponds or creeks", pct) \
    X (f_lily, 0.7f, "Lilies", pct) \
    X (f_fire, 0.6f, "Fireflies over water", pct) \
    X (f_refl, 0.8f, "Reflections", pct) \
    X (f_rip, 0.35f, "Ripples", pct) \
    X (f_wglow, 0.4f, "Water glow", pct) \
    X (f_lantern, 0.5f, "Lanterns", pct) \
    X (f_ggrass, 0.4f, "Glowing grass", pct) \
    X (f_gflower, 0.5f, "Glowing flowers", pct) \
    X (f_roots, 0.5f, "Glowing roots", pct) \
    X (f_ivyd, 0.55f, "Ivy on trees", pct) \
    X (f_ivy, 0.5f, "Ivy glow", pct) \
    X (f_vines, 0.5f, "Hanging vines", pct) \
    X (f_vinecol, 0.0f, "Vine lights: amber to colour", pct) \
    X (f_plen, 0.4f, "Place length", pct) \
    X (f_ptheme, 0.7f, "Place colours (0 is off)", pct) \
    X (f_wbig, 0.5f, "Large waters", pct) \
    X (f_fish, 0.6f, "Glowing fish in lakes", pct) \
    X (f_lm, 0.5f, "Landmarks", pct) \
    X (f_canopy, 0.35f, "Canopy", pct) \
    X (f_pbs, 0.35f, "Breathe speed", pct) \
    X (f_pbd, 0.5f, "Breathe depth", pct) \
    X (f_pdim, 0.12f, "Dimmed level", pct) \
    X (f_pspd, 0.4f, "Shockwave speed", pct) \
    X (f_ptail, 0.5f, "Afterglow", pct) \
    X (f_bfly, 0.6f, "Butterflies", pct) \
    X (f_life, 0.6f, "Frogs, dragonflies, bats", pct) \
    X (f_leaves, 0.5f, "Falling leaves", pct) \
    X (f_walk, 1.0f, "Boardwalks and stepping stones", pct) \
    X (f_boughs, 0.6f, "Boughs over the path", pct) \
    X (f_back, 0.6f, "Far backdrop", pct) \
    X (f_moth, 0.6f, "Moths", pct) \
    X (f_flies, 0.6f, "Fireflies", pct) \
    X (f_bloom, 0.35f, "Haze glow", pct) \
    X (f_dof, 0.3f, "Soft focus", pct) \
    X (f_spores, 0.5f, "Spores", pct) \
    X (f_sporesz, 0.4f, "Spore size", pct) \
    X (f_sporedrift, 0.35f, "Drift", pct) \
    X (f_hills, 0.45f, "Hills", pct) \
    X (f_mounds, 0.6f, "Mounds and hollows", pct) \
    X (f_wind, 0.5f, "Winding path", pct) \
    X (f_speed, 0.3f, "Speed", pct) \
    X (f_eye, 0.45f, "Eye height", pct) \
    X (f_tilt, 0.5f, "Look up", pct) \
    X (f_sway, 0.4f, "Sway", pct) \
    X (f_bob, 0.25f, "Footsteps", pct) \
    X (f_music, 0.6f, "With music", pct) \
    X (f_mhit, 0.4f, "Hits send a wave", pct) \
    X (f_mlunge, 0.35f, "Hits push forward", pct) \
    X (f_mhigh, 0.5f, "Highs sparkle", pct) \
    X (f_mmid, 0.5f, "Mids sway", pct) \
    X (f_mloud, 0.4f, "Loudness walks faster", pct) \
    X (f_hue, 0.5f, "Hue", hue) \
    X (f_spread, 0.6f, "Colour range", pct) \
    X (f_sat, 0.85f, "Saturation", pct) \
    X (f_hdrift, 0.0f, "Hue drift", pct) \
    X (f_mcol, 0.3f, "Colour on hits", pct) \
    X (f_capw0, 0.5f, "Domes", pct) \
    X (f_capw1, 0.5f, "Flats", pct) \
    X (f_capw2, 0.5f, "Cones", pct) \
    X (f_capw3, 0.5f, "Parasols", pct) \
    X (f_capw4, 0.5f, "Funnels", pct) \
    X (f_capw5, 0.5f, "Bells", pct) \
    X (f_capw6, 0.5f, "Puffballs", pct) \
    X (f_capw7, 0.5f, "Morels", pct) \
    X (f_dens, 0.75f, "Density of everything", pct) \
    X (f_cmist, 0.0f, "Cloud mist", pct) \
    X (f_sharp, 0.5f, "Sharpness", pct) \

#define VIS_CHOICES(Y) \
    Y (surface, 0) \
    Y (form, 0) \
    Y (mirror, 2) \
    Y (tones, 0) \
    Y (trails, 0) \
    Y (shape, 0) \
    Y (sides, 3) \
    Y (tform, 0) \
    Y (ttones, 0) \
    Y (ttrails, 0) \
    Y (tsurface, 0) \
    Y (btype, 0) \
    Y (ltones, 2) \
    Y (ltrails, 0) \
    Y (lsurface, 0) \
    Y (lform, 0) \
    Y (stones, 0) \
    Y (strails, 0) \
    Y (ssurface, 0) \
    Y (sform, 0) \
    Y (btones, 0) \
    Y (btrails, 0) \
    Y (bsurface, 0) \
    Y (bmirror, 0) \
    Y (lmirror, 0) \
    Y (smirror, 0) \
    Y (ktones, 3) \
    Y (ktrails, 0) \
    Y (ksurface, 0) \
    Y (kform, 0) \
    Y (kcolour, 0) \
    Y (kpsyon, 0) \
    Y (kcut, 0) \
    Y (ztones, 3) \
    Y (ztrails, 0) \
    Y (zsurface, 0) \
    Y (zform, 0) \
    Y (zcolour, 0) \
    Y (zpsyon, 0) \
    Y (ptones, 3) \
    Y (ptrails, 0) \
    Y (psurface, 0) \
    Y (pform, 0) \
    Y (pcolour, 0) \
    Y (ppsyon, 0) \
    Y (pdir, 0) \
    Y (psrc, 0) \
    Y (pmirror, 0) \
    Y (vtones, 0) \
    Y (vtrails, 0) \
    Y (vsurface, 0) \
    Y (vform, 0) \
    Y (vcolour, 0) \
    Y (vpsyon, 0) \
    Y (vpat, 0) \
    Y (vmirror, 0) \
    Y (vtape, 0) \
    Y (vfshape, 0) \
    Y (vlshape, 0) \
    Y (vaspect, 0) \
    Y (vfig, 0) \
    Y (icolour, 0) \
    Y (ipsyon, 0) \
    Y (ihit, 0) \
    Y (isrc, 0) \
    Y (lcolour, 0) \
    Y (lpsyon, 0) \
    Y (lhit, 0) \
    Y (bcolour, 0) \
    Y (bpsyon, 0) \
    Y (bhit, 0) \
    Y (broot, 0) \
    Y (wflip, 0) \
    Y (wform, 3) \
    Y (wglow, 1) \
    Y (wgobo, 0) \
    Y (wgwho, 0) \
    Y (wlfrom, 1) \
    Y (wltype, 0) \
    Y (wmix, 0) \
    Y (wmtype, 3) \
    Y (wplby, 0) \
    Y (wpmir, 0) \
    Y (wpon, 0) \
    Y (wpuse, 0) \
    Y (wside, 1) \
    Y (wsrc, 0) \
    Y (wsurface, 0) \
    Y (wtones, 0) \
    Y (wtrail, 0) \
    Y (vvfit, 0) \
    Y (flook, 0) \
    Y (fform, 0) \
    Y (fcap, 0) \
    Y (ftree, 0) \
    Y (fwater, 0) \
    Y (fplace, 0) \
    Y (fqual, 0) \
    Y (fshape, 0) \
    Y (fpulse1, 0) \
    Y (fpulse2, 0) \
    Y (fpulse3, 0) \
    Y (fpulse4, 0) \
    Y (fpulse5, 0) \
    Y (fwith1, 0) \
    Y (fwith2, 3) \
    Y (fwith3, 0) \
    Y (fwith4, 4) \
    Y (fpgeo, 0) \
    Y (fleafsh, 0) \

