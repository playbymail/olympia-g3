/*
 *  Real libc prototypes (Phase 4 modernization).  Included first, above the
 *  engine's abs()/char-class shadow macros below, so the system declarations
 *  are seen before the macros redefine those names — otherwise the macros
 *  rewrite the system headers.  Gives 64-bit-correct prototypes for the libc
 *  functions the engine calls implicitly (str*, atoi, system, open, ...).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>

/* BUGFIX (modernization): use varargs and forward declarations */
#include "legacy.h"
/* BUGFIX (modernization): update lists to use 64-bit pointers */
#include "../lib/lists.h"
/* BUGFIX (modernization): use an updated malloc/realloc/free */
#include "../lib/checked_alloc.h"

#define	TRUE	1
#define	FALSE	0

#define		LEN		2048	/* generic string max length */

#define	abs(n)		((n) < 0 ? ((n) * -1) : (n))

#undef isalpha
#define	isalpha(c)	(((c)>='a' && (c)<='z') || ((c)>='A' && (c)<='Z'))

#undef isdigit
#define	isdigit(c)	((c) >= '0' && (c) <= '9')

#define	iswhite(c)	((c) == ' ' || (c) == '\t')

#undef tolower
#if 1
#define	tolower(c)	(lower_array[c])
extern char lower_array[];
#else
#define	tolower(c)	(((c) >= 'A' && (c) <= 'Z') ? ((c) - 'A' + 'a') : (c))
#endif

#undef toupper
#define	toupper(c)	(((c) >= 'a' && (c) <= 'z') ? ((c) - 'a' + 'A') : (c))

extern char *str_save(char *);

extern char *getlin(FILE *);
extern char *getlin_ew(FILE *);
extern int i_strncmp(char *s, char *t, int n);
extern int i_strcmp(char *s, char *t);
extern int fuzzy_strcmp(char *, char *);
extern int rnd(int low, int high);

/*
 *  Assertion verifier
 */

extern void asfail(char *file, int line, char *cond);

#ifdef __STDC__
#define	assert(p)	if(!(p)) asfail(__FILE__, __LINE__, #p);
#else
#define	assert(p)	if(!(p)) asfail(__FILE__, __LINE__, "p");
#endif


extern int readfile(char *path);
extern char *readlin(void);
extern char *readlin_ew(void);
extern char *eat_leading_trailing_whitespace(char *s);

/* z.c functions that don't reach oly.h's generated proto.h */
extern void closefile(char *path);
extern void copy_fp(FILE *a, FILE *b);
extern void init_lower(void);
extern void lcase(char *s);
extern void test_random(void);

/* rnd.c (MD5 RNG) functions; rnd.c includes z.h, not oly.h */
extern void MD5(void *dest, void *orig, int len);
extern void load_seed(char *fnam);
extern void save_seed(char *fnam);
extern int md5_int(int a, int b, int c, int d);

extern int int_comp(const void *av, const void *bv);

/*
 *  NULL-tolerant qsort wrapper (issue #69).  An empty olympia list is a NULL
 *  base with nmemb 0; glibc declares qsort's base nonnull, so passing it trips
 *  UBSan even though the sort is a no-op.  Skipping nmemb < 2 sidesteps it and
 *  is byte-neutral (0 or 1 elements are already sorted).
 */
extern void safe_qsort(void *base, size_t nmemb, size_t size,
		int (*comp)(const void *av, const void *bv));
