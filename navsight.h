/* SPDX-License-Identifier: MIT
 * NAVALM contributions: Copyright (c) 2026 Chris Maness.
 * See LICENSE, THIRD_PARTY_NOTICES.md, and SAFETY.md.
 */
#ifndef NAVSIGHT_H
#define NAVSIGHT_H

#include <stddef.h>
#include <stdio.h>

/* ------------------------------------------------------------------
   navalm 2.0 sight / LOP layer

   A Sight holds only what the observer supplied.  Everything else is
   recomputed from it, so an edited sight is re-reduced rather than
   patched, and the save file survives changes to the engine.
   ------------------------------------------------------------------ */

#define NAVSIGHT_LABEL 48
#define NAVSIGHT_NAME  32

typedef struct {
    int    id;
    char   body[NAVSIGHT_NAME];   /* sun moon mercury venus mars jupiter saturn star */
    char   star[NAVSIGHT_NAME];   /* star name when body is "star" */

    int    y, mo, d, h, mi;       /* UTC */
    double s;

    double hs_deg;                /* sextant altitude, degrees */
    double ie_min;                /* index error magnitude, arcminutes */
    int    ie_on_arc;             /* 1 = on arc (IC subtracts), 0 = off arc */

    int    artificial;            /* 1 = artificial horizon (halve, no dip) */
    double he;                    /* height of eye, sea horizon only */
    int    he_metres;             /* 1 = metres, 0 = feet */

    int    limb;                  /* +1 lower, 0 center, -1 upper */
    double temp_c;
    double press_mb;

    double dr_lat;                /* degrees, north positive */
    double dr_lon;                /* degrees, EAST positive */

    char   label[NAVSIGHT_LABEL];

    int    has_motion;            /* running fix: vessel motion for advancing */
    double course, speed;         /* degrees true, knots */
    double set, drift;            /* degrees true, knots */
    double short_horizon_nm;     /* 0 = sea horizon; >0 = nearer waterline distance NM */
    int reduce_at_dr;             /* 1 = use entered DR; 0 = whole-degree HO 229 AP */
    /* Audit only: y/mo/d/h/mi/s already hold corrected UTC. Never reapply this. */
    char clock_name[NAVSIGHT_NAME], clock_watch[32];
    double clock_correction_sec;
    /* Derived LOP: no raw Hs. The component corrections are already in Ho. */
    int cluster_used, cluster_total;
    double cluster_ho, cluster_sd_min;
} Sight;

typedef struct {
    /* Hs -> Ho */
    double hs, ic_min, halved, dip_min, ha;
    double r0_min, f, r_min, sd_min, sd_raw_min, par_min, hp_min, ho;
    int    used_sd, used_par;

    /* almanac, hourly row + increments */
    int    hour_h;
    double frac_hour;
    double gha_hour, inc_deg, v_min, vcorr_min, gha;
    double dec_hour, d_min, dcorr_min, dec;
    double sha_deg;               /* stars */
    double gha_aries_hour, gha_aries;
    int    is_star, has_v;
    double gha_exact, dec_exact;  /* engine at the exact instant, for the check line */

    /* assumed position and HO 229 */
    double ap_lat, ap_lon;
    int    lha;                  /* whole-degree HO 229 lookup only */
    double lha_deg;              /* continuous LHA, including direct-at-DR mode */
    int    same_name;
    int    dec_deg_whole;
    double tab_hc_min, d_tab_min, dec_inc_min, dcorr229_min, secdiff_min, hc_min;
    double z, zn;

    double intercept_nm;          /* + toward, - away */
} Reduction;

/* Validate stored/API inputs before any astronomy or integer conversions.
 * Zero latitude/longitude are valid; absent GUI coordinates must be rejected
 * before a Sight is constructed. Returns non-zero with a message in err. */
int  navsight_validate(const Sight *si, char *err, size_t errn);

/* Reduce a sight.  Returns 0 on success, non-zero with a message in err. */
int  navsight_reduce(const Sight *si, Reduction *r, char *err, size_t errn);

/* ICE-style planning data at the exact DR, without an observed altitude.
 * Corrections assume standard atmosphere and the Sun/Moon lower limb;
 * they exclude dip and index error and do not change the sight reducer. */
typedef struct {
    int available, always_above, always_below;
    int count[3];              /* rise, upper meridian passage, set */
    double hours[3][2];        /* hours since LMT midnight; retain two events */
} NavDailyEvents;

typedef struct {
    char name[NAVSIGHT_NAME];
    int is_aries, have_corrections, have_azimuth;
    double gha, dec, hc, zn;
    double refr_min, sd_min, par_min, sum_min;
    NavDailyEvents events;
} NavPaperRow;

typedef struct {
    int y, mo, d, h, mi;
    double s, delta_t, dr_lat, dr_lon;
    int local_y, local_mo, local_d; /* LMT date containing the lookup instant */
    NavPaperRow rows[3];       /* requested object, Sun if different, Aries */
    size_t n;
} NavPaper;

int navsight_paper(const Sight *si, NavPaper *p, char *err, size_t errn);
void navsight_print_paper(FILE *out, const NavPaper *p, int width);
const char *navsight_fmt_event(const NavDailyEvents *e, int kind, char *out, size_t n);

/* Find exact upper meridian crossings in the half-open UTC interval.
 * UTC is used as UT1, as in the rest of the almanac. */
#define NAV_TRANSIT_MAX 4
int navsight_transits(const Sight *ap, double start_jd, double end_jd,
                      double jd[NAV_TRANSIT_MAX], size_t *count, char *err, size_t errn);

/* Printing */
void navsight_print_correction(FILE *out, const Sight *si, const Reduction *r);
void navsight_print_reduction(FILE *out, const Sight *si, const Reduction *r);
void navsight_print_brief(FILE *out, const Sight *si, const Reduction *r);

/* Combine a short stationary series at one DR. Inlier flags and residuals
   are in input order. The output uses an observed epoch near the midpoint. */
#define NAV_CLUSTER_MAX 128
typedef struct {
    Sight sight;
    int keep[NAV_CLUSTER_MAX];
    double residual_min[NAV_CLUSTER_MAX], hc_deg[NAV_CLUSTER_MAX], ho_deg[NAV_CLUSTER_MAX];
    double offset_min;
    double span_sec, cutoff_min;
} NavSightCluster;
int navsight_cluster(const Sight *sel, size_t n, int reject, NavSightCluster *out,
                     char *err, size_t errn);

/* Store: ~/.naval.save (override with NAVALM_SAVE) */
typedef struct {
    Sight *v;
    size_t n, cap;
} SightStore;

const char *navsight_store_path(void);
int  navsight_store_load(SightStore *st, char *err, size_t errn);
int  navsight_store_save(const SightStore *st, char *err, size_t errn);
/* Portable backup of the complete native log. Loading a backup is strict. */
int  navsight_store_export(const SightStore *st, const char *path, char *err, size_t errn);
int  navsight_store_import(SightStore *st, const char *path, char *err, size_t errn);
void navsight_store_free(SightStore *st);
int  navsight_store_add(SightStore *st, const Sight *si);      /* assigns id */
Sight *navsight_store_find(SightStore *st, int id);
int  navsight_store_delete(SightStore *st, int id);

/* Running fix.  Advances each selected LOP to fix_* using its own motion,
   then solves for the position.  n>=2.  For n>=3 an uncertainty is given. */
typedef struct {
    double lat, lon;              /* fix, east-positive longitude */
    double residual_nm[16];       /* per-LOP distance from the fix to its LOP */
    double advanced_nm[16];       /* how far each LOP was advanced */
    double advanced_brg[16];
    double rms_nm;
    double semi_major_nm, semi_minor_nm, ellipse_brg;   /* 1-sigma, n>=3 */
    int    have_ellipse;
    int    fy, fmo, fd, fh, fmi;  /* fix time, UTC */
    double fs;
} FixResult;

int navsight_fix(const Sight *sel, const Reduction *red, size_t n,
                 int have_at, int ay, int amo, int ad, int ah, int ami, double as,
                 FixResult *out, char *err, size_t errn);

/* Centroid applies only to three LOPs. Two intersect; larger sets use least squares.
   Centroid has no least-squares uncertainty ellipse. All motion is retained. */
int navsight_fix_method(const Sight *,const Reduction *,size_t,
 int,int,int,int,int,int,double,FixResult *,int centroid,char *,size_t);

/* Known-position index check at this sight's saved DR and UTC.
   Residuals are Ho - Hc; signed corrections are applied to raw Hs. */
typedef struct {
    double residual_saved_min, residual_zero_min;
    double saved_ic_min, required_ic_min;
} NavIndexCheck;

int navsight_index_check(const Sight *si, NavIndexCheck *out, char *err, size_t errn);

/* Fuzzy star lookup.
 * Tries, in order: the engine's exact match, then a case-insensitive prefix
 * match, then a substring match, ignoring spaces, hyphens and apostrophes.
 * Fills idx[] with up to max matches and returns how many were found (which
 * may be larger than max).  One match means it resolved; more means the
 * caller should ask which one. */
size_t navsight_star_match(const char *query,int *idx,size_t max);

/* Formatting helpers (shared with main) */
const char *navsight_fmt_lat(double deg,char *buf,size_t n);
/* single-body lookups keep the second decimal of a minute: DDD MM.mm */
const char *navsight_fmt_lat2(double deg,char *buf,size_t n);
const char *navsight_fmt_gha2(double deg,char *buf,size_t n);
/* right ascension as degrees, minutes and seconds */
const char *navsight_fmt_ra(double deg,char *buf,size_t n);
const char *navsight_fmt_lon(double deg,char *buf,size_t n);
const char *navsight_fmt_gha(double deg,char *buf,size_t n);

/* Command entry point: handles transit, sight, lop, fix and setup; -1 if not ours */
int navsight_command(int argc,char **argv);

/* Helpers shared with main() */
double navsight_jd(const Sight *si);
int    navsight_body_index(const char *name);   /* -1 if not a body name */

#endif
