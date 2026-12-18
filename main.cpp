#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
#include "models/vasicek.hpp"
#include "gnuplot-iostream.h"

using namespace std;

void plotInteractive(Gnuplot& gp, int count, int steps, double horizon);

int main() {
    double r = 0.02;
    double sigma = 0.2;
    double kappa = 0.8;
    double theta = 0.05;
    double T = 5;
    vasicek V(theta, kappa, sigma, r);

    // Limit only the number of columns shown. The model still uses its own N and M.
    const int displayed = min(64, static_cast<int>(vasicek::N));
    if (displayed < 1 || vasicek::M < 1) {
        cerr << "The plot needs at least one path and one time step.\n";
        return 1;
    }

    Gnuplot gp("gnuplot -persist");
    gp << setprecision(17) << "$rates << EOD\n";
    for (int j = 0; j <= vasicek::M; ++j) {
        double step = j * T / vasicek::M;
        vector<double> paths = V.rate(step);
        if (paths.size() < static_cast<size_t>(displayed)) {
            gp << "EOD\n";
            cerr << "Too few rates for the plot at step " << j << '\n';
            return 1;
        }
        gp << step;
        for (int i = 0; i < displayed; ++i) {
            gp << " " << paths[i];
        }
        gp << "\n";
    }
    gp << "EOD\n";
    plotInteractive(gp, displayed, vasicek::M, T);
    return 0;
}

// All interaction takes place in Gnuplot, using only the existing $rates block.
// Column 1 is time in years. Column i+2 is the rate at zero-based index i.
void plotInteractive(Gnuplot& gp, int count, int steps, double horizon) {
    gp << "N = " << count << "\nM = " << steps << "\nT = " << horizon << "\n";
    gp << R"GP(
set term qt 0 size 1100,700 noenhanced font 'Arial,12' title 'Vasicek paths'
set mouse
dt = T / (1.0*M)
ink = '#172D42'
muted = '#50677D'
blue = '#328DD0'
orange = '#EF7123'

left = 0.092
right = 0.963
bottom = 0.256
top = 0.833

set lmargin at screen left
set rmargin at screen right
set bmargin at screen bottom
set tmargin at screen top

set xlabel 'Time (years)'
set ylabel 'Short rate (%)'
set xrange [0:T]
set grid ytics
unset key

i = N > 7 ? 7 : 0
j = int(0.6*M+0.5)
others = 1

clamp(v,limit) = int(v < 0 ? 0 : (v > limit ? limit : v))
while (1) {
    t = real(word($rates[j+1],1))
    rate = 100.0 * real(word($rates[j+1], i+2))
    if (others) {
        set arrow 5 from screen left,0.88 to screen 0.122,0.88 nohead lw 2 lc rgb '#8CC8F3'
        set label 2 'Other paths' at screen 0.134,0.88 tc rgb muted
    } else {
        unset arrow 5
        set label 2 'Single path' at screen left,0.88 tc rgb muted
    }
    set label 4 sprintf('Path %d', i) at screen 0.304,0.88 tc rgb ink
    set label 5 sprintf('paths[%d][%d] = %.3f%%', j, i, rate) at screen right,0.94 right font 'Arial Bold,15' tc rgb ink
    set label 6 sprintf('Time  %.2f years', t) at screen right,0.88 right tc rgb muted
    set arrow 2 from first t,graph 0 to first t,graph 1 nohead dt 2 lw 1.5 lc rgb muted
    px = left + (0.474-left) * i / (N > 1 ? N-1.0 : 1.0)
    tx = 0.58 + (right-0.58) * j / M
    set label 7 'Path index    (A / D)' at screen left,0.142 tc rgb muted
    set label 8 sprintf('%d',i) at screen 0.474,0.142 right tc rgb ink
    set label 9 'Time step    (J / L)' at screen 0.58,0.142 tc rgb muted
    set label 10 sprintf('%d',j) at screen right,0.142 right tc rgb ink
    set arrow 3 from screen left,0.095 to screen 0.474,0.095 nohead lw 4 lc rgb '#D6E3EC'
    set arrow 4 from screen 0.58,0.095 to screen right,0.095 nohead lw 4 lc rgb '#D6E3EC'
    set label 11 '' at screen px,0.095 front point pt 7 ps 1.8 lc rgb ink
    set label 12 '' at screen tx,0.095 front point pt 7 ps 1.8 lc rgb ink
    # Convert decimal rates to percentages only for display.
    last = others ? N+1 : 1
    plot for [c=2:last] $rates using 1:(100.0*column(c)) with lines lw 1.25 lc rgb '#CC3199EF', \
         for [c=2:last] $rates every ::j::j using 1:(100.0*column(c)) with points pt 7 ps 0.55 lc rgb blue, \
         $rates using 1:(100.0*column(i+2)) with lines lw 3.6 lc rgb orange, \
         $rates every ::j::j using 1:(100.0*column(i+2)) with points pt 7 ps 2 lc rgb 'white', \
         $rates every ::j::j using 1:(100.0*column(i+2)) with points pt 7 ps 1.45 lc rgb orange
    pause mouse button1,keypress,close
    k = exists("MOUSE_KEY") ? MOUSE_KEY : -1
    # Window close, Escape or Q exits. A/D change the path, J/L the date.
    if (k < 0 || k == 27 || k == 113 || k == 81) { break }
    if (k == 97 || k == 65) { i = clamp(i-1,N-1) }
    if (k == 100 || k == 68) { i = clamp(i+1,N-1) }
    if (k == 106 || k == 74) { j = clamp(j-1,M) }
    if (k == 108 || k == 76) { j = clamp(j+1,M) }
    if (k == 32) { others = !others }
    if (exists("MOUSE_BUTTON") && MOUSE_BUTTON == 1) {
        # Convert the mouse position from axis coordinates to screen fractions.
        x = left + (right-left)*(MOUSE_X-GPVAL_X_MIN)/(GPVAL_X_MAX-GPVAL_X_MIN)
        y = bottom + (top-bottom)*(MOUSE_Y-GPVAL_Y_MIN)/(GPVAL_Y_MAX-GPVAL_Y_MIN)
        if (y >= bottom && y <= top) { j = clamp(MOUSE_X/dt + 0.5,M) }
        if (abs(y-0.095) < 0.035) {
            if (x < 0.52) { i = clamp((x-left)/(0.474-left)*(N-1)+0.5,N-1) }
            if (x > 0.52) { j = clamp((x-0.58)/(right-0.58)*M+0.5,M) }
        }
    }
}
set term qt 0 close
)GP";
    gp.flush();
}
