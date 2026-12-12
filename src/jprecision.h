/*
 * jprecision.h
 *
 * BruceOS: libjpeg-turbo built without its 12-bit and/or 16-bit data
 * precision modules (WITH_12BIT / WITH_16BIT off in CMake).  The modules'
 * sources are not compiled, so the shared code that would select one of them
 * -- jdmaster.c, jcinit.c, jdtrans.c -- gets each of their init functions as
 * the same "bad precision" error instead of a call.  That error is
 * unreachable anyway: jdinput.c and jcmaster.c refuse those precisions up
 * front, with JMAX_PRECISION and JMAX_LOSSY_PRECISION below.  Include after
 * jpegint.h and jerror.h.
 */

#ifndef JPRECISION_H
#define JPRECISION_H

/* The highest data precision accepted: lossless, and lossy (8 or 12). */
#if !defined(NO_16BIT_SAMPLES)
#define JMAX_PRECISION  16
#elif !defined(NO_12BIT_SAMPLES)
#define JMAX_PRECISION  12
#else
#define JMAX_PRECISION  8
#endif
#ifndef NO_12BIT_SAMPLES
#define JMAX_LOSSY_PRECISION  12
#else
#define JMAX_LOSSY_PRECISION  8
#endif

#ifdef NO_12BIT_SAMPLES
#define j12init_c_main_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_c_prep_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_c_coef_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_color_converter(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_downsampler(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_forward_dct(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_c_diff_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_lossless_compressor(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_d_main_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_d_coef_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_d_post_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_inverse_dct(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_upsampler(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_color_deconverter(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_1pass_quantizer(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_2pass_quantizer(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_merged_upsampler(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_d_diff_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j12init_lossless_decompressor(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#endif

#ifdef NO_16BIT_SAMPLES
#define j16init_c_main_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_c_prep_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_color_converter(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_downsampler(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_c_diff_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_lossless_compressor(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_d_main_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_d_post_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_upsampler(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_color_deconverter(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_d_diff_controller(cinfo, unused1) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#define j16init_lossless_decompressor(cinfo) \
  ERREXIT1(cinfo, JERR_BAD_PRECISION, (cinfo)->data_precision)
#endif

#endif /* JPRECISION_H */
