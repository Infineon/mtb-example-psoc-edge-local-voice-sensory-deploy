/* Sensory Confidential
 * Copyright (C)2017-2025 Sensory, Inc. https://sensory.com/
 *
 * Custom initialization for TrulyNatural SDK 7.6.x
 * created from SMART_LIGHT_USA-ethos-u55-128-infineon-ram.snsr
 *
 * Include this file in the build, and compile with:
 *
 *    -DSNSR_USE_SUBSET
 *
 * See the TrulyNatural SDK documentation for additional detail.
 *------------------------------------------------------------------------------
 */

#if defined(__cplusplus)
extern "C" {
#endif

#include <snsr.h>

#if SNSR_VERSION_MAJOR != 7 || SNSR_VERSION_MINOR != 6
# error Incorrect TrulyNatural SDK version, initialization code requires 7.6.x
#endif

#if !SNSR_IS_TRULYNATURAL
#  error This custom initialization requires a TrulyNatural SDK
#endif

SnsrRC dataFlow_register_acmodelTflite(void);
SnsrRC g517f(void);
SnsrRC a519a(void);
SnsrRC k51ar(void);
SnsrRC b51cj(void);
SnsrRC q51dd(void);
SnsrRC a51fd(void);
SnsrRC j520j(void);
SnsrRC y522i(void);
SnsrRC u527h(void);
SnsrRC z52an(void);
SnsrRC m52du(void);
SnsrRC f531e(void);
SnsrRC u535d(void);
SnsrRC l533n(void);
SnsrRC v536n(void);
SnsrRC f537i(void);
SnsrRC w53bc(void);
SnsrRC n53cv(void);
SnsrRC b53fp(void);
SnsrRC h546e(void);
SnsrRC l547f(void);
SnsrRC k549h(void);
SnsrRC m54bt(void);
SnsrRC v54cx(void);
SnsrRC c54em(void);
SnsrRC l551a(void);
SnsrRC d802d(SnsrSession *s, const char *v, unsigned f);

SnsrRC snsrNewSubset(SnsrSession *session, const char *version)
{
  SnsrRC r = SNSR_RC_OK;
  SnsrRC (*init[])(void) = {
    dataFlow_register_acmodelTflite, g517f, a519a, k51ar, b51cj,
    q51dd, a51fd, j520j, y522i, u527h, z52an, m52du, f531e, u535d,
    l533n, v536n, f537i, w53bc, n53cv, b53fp, h546e, l547f, k549h,
    m54bt, v54cx, c54em, l551a,
    NULL
  };
  int i;
  for (i = 0; init[i]; i++)
    if ((r = init[i]()) != SNSR_RC_OK) break;
  if (r != SNSR_RC_OK) return SNSR_RC_ELEMENT_INIT_FAILED;
  return d802d(session, version, 1);
}

#if defined(__cplusplus)
}
#endif
