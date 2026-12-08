// SPDX-License-Identifier: GPL-3.0-or-later
// Standalone coefficient program using pinned FluidEQ filter designs.
// It is not linked into Cinder-derived executables or the audio shim.
#include "fluideq/biquad.h"
#include <array>
#include <cmath>
#include <complex>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

using Section = std::array<double, 5>;
struct Band { FeqFilterType type; double hz, db, q; };

static bool valid(const Section& k) {
    for (double v : k) if (!std::isfinite(v) || std::fabs(v) >= 1e6) return false;
    // Stored feedback coefficients are negated for the existing PCM cascade.
    return std::fabs(k[4]) < 1 && std::fabs(k[3]) < 1 - k[4];
}
static double response(const std::vector<Section>& sections, double rate, double hz) {
    const auto z = std::polar(1.0, -2 * 3.14159265358979323846 * hz / rate);
    double db = 0;
    for (const auto& k : sections)
        db += 20 * std::log10(std::abs((k[0] + k[1] * z + k[2] * z * z) / (1.0 - k[3] * z - k[4] * z * z)));
    return db;
}
int main() {
    std::cin.imbue(std::locale::classic());
    std::cout.imbue(std::locale::classic());
    std::string input, line;
    char bytes[4097];
    std::cin.read(bytes, sizeof bytes);
    if (std::cin.gcount() > 4096) return 2;
    input.assign(bytes, static_cast<size_t>(std::cin.gcount()));
    std::istringstream stream(input);
    stream.imbue(std::locale::classic());
    double preamp;
    if (!std::getline(stream, line)) return 3;
    std::istringstream first(line); first.imbue(std::locale::classic());
    std::string key, extra;
    if (!(first >> key >> preamp) || key != "preamp" || (first >> extra) || !std::isfinite(preamp) || std::fabs(preamp) > 30) return 3;
    std::vector<Band> bands;
    while (std::getline(stream, line)) {
        std::istringstream row(line); row.imbue(std::locale::classic());
        std::string kind; Band b{};
        if (!(row >> kind >> b.hz >> b.db >> b.q) || (row >> extra)) return 4;
        if (kind == "PK") b.type = FEQ_FILTER_PK;
        else if (kind == "LSC") b.type = FEQ_FILTER_LSC;
        else if (kind == "HSC") b.type = FEQ_FILTER_HSC;
        else return 4;
        if (!std::isfinite(b.hz) || !std::isfinite(b.db) || !std::isfinite(b.q) || b.hz < 10 || b.hz > 30000 || std::fabs(b.db) > 30 || b.q < .05 || b.q > 30 || bands.size() == 16) return 4;
        bands.push_back(b);
    }
    if (bands.empty()) return 4;
    // Keep the same rate set, cutoff policy and preamp/headroom semantics.
    const unsigned rates[] = {32000,44100,48000,88200,96000,176400,192000,352800,384000};
    std::ostringstream output; output.imbue(std::locale::classic());
    output << std::scientific << std::setprecision(17);
    for (unsigned rate : rates) {
        std::vector<Section> sections;
        for (const auto& b : bands) {
            if (b.hz >= .45 * rate) continue;
            auto c = feq_biquad_coefficients_matched(b.type, b.hz, b.db, b.q, rate);
            Section k = {c.b0,c.b1,c.b2,-c.a1,-c.a2};
            if (!valid(k)) return 5;
            sections.push_back(k);
        }
        if (sections.empty()) return 5;
        double peak = -1e300;
        for (double hz = 20; hz <= std::fmin(.45 * rate, 20000.0); hz *= std::pow(2.0, 1.0/24.0))
            peak = std::fmax(peak, response(sections, rate, hz));
        if (!std::isfinite(peak)) return 5;
        double scale = std::pow(10.0, std::fmin(preamp, -peak) / 20.0);
        for (int i = 0; i < 3; ++i) sections[0][i] *= scale;
        output << rate;
        for (const auto& k : sections) {
            if (!valid(k)) return 5;
            for (double v : k) output << ' ' << v;
        }
        output << '\n';
    }
    std::cout << output.str();
    return std::cout.good() ? 0 : 6;
}
