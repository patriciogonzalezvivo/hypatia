/*****************************************************************************\
 * Chiron.cpp
 *
 * Chiron's heliocentric position: JPL Horizons table, interpolated.
 *
\*****************************************************************************/

#include "hypatia/MathOps.h"
#include "hypatia/TimeOps.h"
#include "hypatia/models/Chiron.h"

#include "ChironTable.h"

#include <math.h>

// Osculating elements from the JPL Small-Body Database, epoch JD 2461200.5,
// ecliptic and equinox J2000. Only used outside the table.
static void keplerPosition (const double _jd, double* _xyz) {
    const double a = 13.68426760850124;
    const double e = 0.3797656311453571;
    const double inc = MathOps::toRadians(6.930574468846328);
    const double node = MathOps::toRadians(209.2961258613147);
    const double arg = MathOps::toRadians(339.2878326589729);
    const double ma = MathOps::toRadians(fmod(216.7198966018106 + 0.0194702593257484 * (_jd - 2461200.5), 360.0));

    double ea = ma;
    for (int i = 0; i < 30; i++)
        ea -= (ea - e * sin(ea) - ma) / (1.0 - e * cos(ea));

    const double x = a * (cos(ea) - e);
    const double y = a * sqrt(1.0 - e * e) * sin(ea);
    const double cw = cos(arg), sw = sin(arg), cO = cos(node), sO = sin(node), ci = cos(inc), si = sin(inc);

    _xyz[0] = (cw * cO - sw * sO * ci) * x + (-sw * cO - cw * sO * ci) * y;
    _xyz[1] = (cw * sO + sw * cO * ci) * x + (-sw * sO + cw * cO * ci) * y;
    _xyz[2] = (sw * si) * x + (cw * si) * y;
}

void Chiron::position (const double _jd, double* _xyz) {
    const double u = (_jd - CHIRON_JD0) / CHIRON_STEP;
    if (u < 0.0 || u >= (double)(CHIRON_ROWS - 1)) {
        keplerPosition(_jd, _xyz);
        return;
    }

    // cubic Hermite between the two rows around the date
    const int k = (int)u;
    const double t = u - k, t2 = t * t, t3 = t2 * t, h = CHIRON_STEP;
    const double h00 = 2.0 * t3 - 3.0 * t2 + 1.0;
    const double h10 = t3 - 2.0 * t2 + t;
    const double h01 = -2.0 * t3 + 3.0 * t2;
    const double h11 = t3 - t2;
    for (int i = 0; i < 3; i++)
        _xyz[i] = h00 * CHIRON_TABLE[k][i] + h10 * h * CHIRON_TABLE[k][i + 3] + h01 * CHIRON_TABLE[k + 1][i] + h11 * h * CHIRON_TABLE[k + 1][i + 3];
}

void Chiron::calcAllLocs (double& _lon, double& _lat, double& _rad, const double _jc) {
    double v[3];
    position((_jc * TimeOps::DAYS_PER_CENTURY) + TimeOps::J2000, v);

    _rad = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    _lat = asin(v[2] / _rad);
    _lon = atan2(v[1], v[0]);

    // from the equinox of J2000 to the equinox of date: general precession in longitude
    _lon += MathOps::toRadians(1.396971 * _jc);
}
