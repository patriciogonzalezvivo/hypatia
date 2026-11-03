/*****************************************************************************\
 * Chiron.h
 *
 * Chiron (2060 Chiron, 95P) is a centaur between Saturn and Uranus. It has
 * no analytic theory, so its heliocentric position is interpolated from a
 * table of JPL Horizons positions and velocities (1700-2300). Outside that
 * range it falls back to a single osculating orbit, which is only good to a
 * degree or two within a few decades of its epoch (JD 2461200.5): Saturn
 * and Uranus pull on it, and that same orbit is 14 degrees off by 1816.
 *
\*****************************************************************************/

#pragma once

class Chiron {
public:
    // Heliocentric ecliptic position of date: longitude and latitude in
    // radians, radius in AU (the same frame as Pluto::calcAllLocs).
    static void calcAllLocs (double& _lon, double& _lat, double& _r, const double _jcentury);

    // Heliocentric position (AU), ecliptic and equinox J2000.
    static void position (const double _jd, double* _xyz);
};
