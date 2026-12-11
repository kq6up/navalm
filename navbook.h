/* SPDX-License-Identifier: MIT */
#ifndef NAVBOOK_H
#define NAVBOOK_H
#include <functional>
#include <string>
#include <vector>

namespace navbook {
enum class Format { Pdf, Latex };
enum class Reduction { None, Formulas, Ageton, Both };
struct Options {
    int year = 2027;
    Format format = Format::Pdf;
    bool shade_rows = false;
    bool sun_moon = true, planets = true, stars = true;
    bool events = true, increments = true, corrections = true;
    Reduction reduction = Reduction::Both;
};
// Call from one thread only: the shared astronomy engine is not reentrant.
// The callback returns false to cancel. No destination file is touched here.
std::string generate(const Options &, const std::function<bool(int, const std::string &)> & = {});
// Content may be PDF bytes or self-contained LaTeX source.
void save(const std::string &path, const std::string &content);

// Independently generated, standard-atmosphere Moon limb correction tables.
// Ha is apparent altitude in degrees; HP and returned corrections are minutes.
// limb: +1 lower, -1 upper. Second correction uses a 0,5,...85 degree band.
struct MoonCorrections {
    static double refraction(double ha);
    static double total(double ha, double hp, int limb);
    static double first(double ha);
    static double second(double hp, int band, int limb);
};

// Values used by the printed tables and by the independent numerical audit.
class Ageton {
    std::vector<double> a_;
  public:
    static constexpr double step = 0.5 / 60.;
    static constexpr double scale = 100000.;
    Ageton();
    double a(double degrees, bool interpolate = false) const;
    double b(double degrees, bool interpolate = false) const;
    double inverse_a(double value, bool interpolate = false) const;
    double inverse_b(double value, bool interpolate = false) const;
    struct Result {
        bool usable = false;
        double altitude = 0, azimuth = 0, r = 0, q = 0;
        std::string reason;
    };
    Result reduce(double latitude, double declination, double lha,
                  bool interpolate = false) const;
};
}
#endif
