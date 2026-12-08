#pragma once

// How hard the machine is working, for the meters in the top bar.
namespace SystemLoad
{
    // The share of the whole processor (all cores together) this app has used since the last call, 0..1.
    double cpuShare();
    // How busy the graphics card is right now, 0..1, for everything on the machine; below 0 when it cannot be read.
    double gpuShare();
}
