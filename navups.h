/* SPDX-License-Identifier: MIT */
#ifndef NAVUPS_H
#define NAVUPS_H
#ifdef __cplusplus
extern "C" {
#endif
#include "navsight.h"
/* malloc-owned vector export; null on validation failure. format: 0 SVG, 1 PDF. */
char *navups_export(const Sight *,const Reduction *,size_t,const FixResult *,
 double latitude,double longitude,int longitude_labels,int a4,int format,int centroid,
 size_t *length,char *error,size_t error_length);
#ifdef __cplusplus
}
#endif
#endif
