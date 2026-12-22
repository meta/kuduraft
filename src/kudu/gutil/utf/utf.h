#ifndef _UTFH_
#define _UTFH_ 1

#include <stdint.h>

// libphonenumber and other libraries carry their own copies of these Plan 9
// routines under the same names.
#define charntorune kudu_charntorune
#define runetochar kudu_runetochar

typedef signed int Rune; /* Code-point values in Unicode 4.0 are 21 bits wide.*/

enum {
  UTFmax = 4, /* maximum bytes per rune */
  Runesync = 0x80, /* cannot represent part of a UTF sequence (<) */
  Runeself = 0x80, /* rune and UTF sequences are the same (<) */
  Runeerror = 0xFFFD, /* decoding error in UTF */
  Runemax = 0x10FFFF, /* maximum rune value */
};

#ifdef __cplusplus
extern "C" {
#endif

/*
 * rune routines
 */

/*
 * These routines were written by Rob Pike and Ken Thompson
 * and first appeared in Plan 9.
 * SEE ALSO
 * utf (7)
 * tcs (1)
 */

// runetochar copies (encodes) one rune, pointed to by r, to at most
// UTFmax bytes starting at s and returns the number of bytes generated.

int runetochar(char* s, const Rune* r);

// charntorune is like chartorune, except that it will access at most
// n bytes of s.  If the UTF sequence is incomplete within n bytes,
// charntorune will set *r to Runeerror and return 0. If it is complete
// but not in UTF format, it will set *r to Runeerror and return 1.
//
// Added 2004-09-24 by Wei-Hwa Huang

int charntorune(Rune* r, const char* s, int n);

// (The comments in this file were copied from the manpage files rune.3,
// isalpharune.3, and runestrcat.3. Some formatting changes were also made
// to conform to Google style. /JRM 11/11/05)

#ifdef __cplusplus
}
#endif

#endif
