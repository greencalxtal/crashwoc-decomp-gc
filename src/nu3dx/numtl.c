#include "numtl.h"
#include "../numath.h"
#include "../nuraster/dxframe.h"

u32 NuTexUnRef(s32 id);
void GS_DrawQuadListSetVert(struct _GS_VECTOR3*, float, float);

static const unsigned long D3DSIMPLERENDERSTATEENCODE[82] = {
    0x00040260, 0x00040264, 0x00040268, 0x0004026C, 0x00040270, 0x00040274,
    0x00040278, 0x0004027C, 0x00040288, 0x0004028C, 0x00040A60, 0x00040A64,
    0x00040A68, 0x00040A6C, 0x00040A70, 0x00040A74, 0x00040A78, 0x00040A7C,
    0x00040A80, 0x00040A84, 0x00040A88, 0x00040A8C, 0x00040A90, 0x00040A94,
    0x00040A98, 0x00040A9C, 0x00040AA0, 0x00040AA4, 0x00040AA8, 0x00040AAC,
    0x00040AB0, 0x00040AB4, 0x00040AB8, 0x00040ABC, 0x00040AC0, 0x00040AC4,
    0x00040AC8, 0x00040ACC, 0x00040AD0, 0x00040AD4, 0x00040AD8, 0x00040ADC,
    0x000417F8, 0x00041E20, 0x00041E24, 0x00041E40, 0x00041E44, 0x00041E48,
    0x00041E4C, 0x00041E50, 0x00041E54, 0x00041E58, 0x00041E5C, 0x00041E60,
    0x00041D90, 0x00041E74, 0x00041E78, 0x00040354, 0x0004033C, 0x00040304,
    0x00040300, 0x00040340, 0x00040344, 0x00040348, 0x0004035C, 0x00040310,
    0x0004037C, 0x00040358, 0x00040374, 0x00040378, 0x00040364, 0x00040368,
    0x0004036C, 0x00040360, 0x00040350, 0x0004034C, 0x000409F8, 0x00040384,
    0x00040388, 0x00040330, 0x00040334, 0x00040338
};

static const unsigned long D3DTEXTUREDIRECTENCODE[4] = {
    0x00081B00, 0x00081B40, 0x00081B80, 0x00081BC0
};

static const unsigned long D3DDIRTYFROMRENDERSTATE[35] = {
    0x00002000, 0x00002000, 0x00002000, 0x00002000, 0x00002000, 0x00002000,
    0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F, 0x00001200, 0x00003000,
    0x00001000, 0x00001000, 0x00001000, 0x00001000, 0x00001000, 0x00001000,
    0x00001000, 0x00001000, 0x00001000, 0x00001000, 0x00001000, 0x00001000,
    0x00000100, 0x00000100, 0x00000900, 0x00000100, 0x00000100, 0x00000100,
    0x00000100, 0x00000100, 0x00000000, 0x00000000, 0x00000000
};

static const unsigned long D3DDIRTYFROMTEXTURESTATE[22] = {
    0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F,
    0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F, 0x0000000F,
    0x0000480F, 0x00000800, 0x00000800, 0x00000800, 0x00000800, 0x00000800,
    0x00000800, 0x00000800, 0x00000800, 0x00000400
};

s32 initialised = 0;
s32 nummtls = 0;
struct nusysmtl_s* smlist = 0;
#ifdef PORT
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
/* PORT: the static and dynamic passes of every NuMtlRender (~7 a frame)
 * walked all the level's materials (smlist, scattered 0x6c-byte nodes: a
 * cache miss each) to find the few with something to draw. Two sets, in
 * smlist order, keep the candidates: SMW_R the materials whose rndrlist got
 * an item (NuMtlAddRndrItem, the only writer), SMW_D those with a dynamic
 * buffer (geom2d/geom3d, made only by NuMtlGet2d/3dBuffer, kept until the
 * material is destroyed). The passes visit only those, in the same order,
 * with the original per-material code. Rebuilt from smlist whenever it
 * changes. CWOC_SMWALK=0: the full walks; =2: the full walks too, logging
 * how often a material with work was missing from its set. */
#define SMW_R 0
#define SMW_D 1
static int smw_mode = -1;
static unsigned smw_ver = 1, smw_built;
static struct nusysmtl_s **smw_arr;
static int smw_n, smw_cap, smw_hcap;
static int *smw_hash; /* open addressing: index into smw_arr, -1 empty */
static unsigned *smw_bits[2];
static int smw_words;
static int smw_cur[2];

static inline unsigned smw_h(const void *p) { return ((unsigned)(uintptr_t)p * 2654435761u) >> 12; }

static void smw_build(void) {
  struct nusysmtl_s *sm;
  int n = 0, i;
  for (sm = smlist; sm != NULL; sm = sm->next) n++;
  if (n > smw_cap) {
    smw_cap = n + 64;
    smw_arr = (struct nusysmtl_s **)realloc(smw_arr, smw_cap * sizeof(*smw_arr));
  }
  if (n * 2 > smw_hcap) {
    smw_hcap = 1024;
    while (smw_hcap < n * 2) smw_hcap *= 2;
    smw_hash = (int *)realloc(smw_hash, smw_hcap * sizeof(int));
  }
  memset(smw_hash, 0xff, smw_hcap * sizeof(int));
  if ((n + 31) / 32 > smw_words || !smw_bits[0]) {
    smw_words = (n + 31) / 32 + 8;
    smw_bits[0] = (unsigned *)realloc(smw_bits[0], smw_words * sizeof(unsigned));
    smw_bits[1] = (unsigned *)realloc(smw_bits[1], smw_words * sizeof(unsigned));
  }
  memset(smw_bits[0], 0, smw_words * sizeof(unsigned));
  memset(smw_bits[1], 0, smw_words * sizeof(unsigned));
  for (i = 0, sm = smlist; sm != NULL; sm = sm->next, i++) {
    unsigned h = smw_h(sm) & (smw_hcap - 1);
    smw_arr[i] = sm;
    while (smw_hash[h] >= 0) h = (h + 1) & (smw_hcap - 1);
    smw_hash[h] = i;
    if (sm->rndrlist != NULL) smw_bits[SMW_R][i >> 5] |= 1u << (i & 31);
    if (sm->geom2d != NULL || sm->geom3d != NULL) smw_bits[SMW_D][i >> 5] |= 1u << (i & 31);
  }
  smw_n = n;
  smw_built = smw_ver;
}

static inline int smw_on(void) {
  if (smw_mode < 0) smw_mode = getenv("CWOC_SMWALK") ? atoi(getenv("CWOC_SMWALK")) : 1;
  if (!smw_mode) return 0;
  if (smw_built != smw_ver) smw_build();
  return 1;
}

/* a material got work: add it to set k (a material not in smlist, never
 * seen, would force a rebuild, which reads every material's state) */
static void smw_mark(int k, struct nusysmtl_s *sm) {
  unsigned h;
  if (!smw_on()) return;
  for (h = smw_h(sm) & (smw_hcap - 1); smw_hash[h] >= 0; h = (h + 1) & (smw_hcap - 1))
    if (smw_arr[smw_hash[h]] == sm) {
      int i = smw_hash[h];
      smw_bits[k][i >> 5] |= 1u << (i & 31);
      return;
    }
  smw_ver++;
}

/* walk set k from smw_cur[k] on: the next member, or NULL */
static struct nusysmtl_s *smw_next(int k) {
  int i = smw_cur[k];
  while (i < smw_n) {
    unsigned w = smw_bits[k][i >> 5] >> (i & 31);
    if (w) {
      i += __builtin_ctz(w);
      smw_cur[k] = i + 1;
      return smw_arr[i];
    }
    i = (i | 31) + 1;
  }
  smw_cur[k] = smw_n;
  return NULL;
}

static struct nusysmtl_s *smw_first(int k) {
  smw_cur[k] = 0;
  return smw_next(k);
}

/* the member just returned has no work left: out of set k */
static inline void smw_drop(int k) {
  int i = smw_cur[k] - 1;
  smw_bits[k][i >> 5] &= ~(1u << (i & 31));
}

/* CWOC_SMWALK=2: materials with work (full walk) missing from set k */
static void smw_verify(int k) {
  static unsigned calls, missing, members;
  struct nusysmtl_s *sm;
  int i;
  for (i = 0, sm = smlist; sm != NULL; sm = sm->next, i++) {
    int work = k == SMW_R ? ((sm->mtl).L == '\0' && sm->rndrlist != NULL)
                          : ((sm->geom3d != NULL && sm->geom3d->geom->vtxcnt != 0) ||
                             (sm->geom2d != NULL && sm->geom2d->geom->vtxcnt != 0));
    int in = i < smw_n && smw_arr[i] == sm && (smw_bits[k][i >> 5] >> (i & 31) & 1);
    if (work && !in) missing++;
    if (in) members++;
  }
  if (++calls % 2000 == 0) {
    extern void port_log(const char *fmt, ...);
    port_log("smwalk: %u missing in %u walks (%u materials, %.1f in the sets per walk)", missing, calls, smw_n,
             members / 2000.0);
    missing = members = 0;
  }
}
#endif
s32 otitem_cnt = 0x7E8;
s32 faceonitem_cnt = 0x200;
s32 faceonmtl_cnt = 0;
s32 stenitem_cnt = 0;
s32 dynamic_glass_item_cnt = 0;
s32 wateritem_cnt = 0;
enum nustencilmode_e stencil_mode = NUSTENCIL_NOSTENCIL;
s32 backbuffer_grabbed_this_frame = 0;
s32 force_glass_screencopy_enable = 1;
s32 IsStencil = 0;
s32 IsObjLit = 0;

static struct nustenitem_s stenitem[512];
static struct nuotitem_s dynamic_glass_items[64];
static struct nuwateritem_s wateritem[512];

struct numtl_s* numtl_white;


static void NuMtlInsert(struct nusysmtl_s* sm);
static void NuMtlOTInsert(struct nuotitem_s *oti);
static void NuMtlAddGlassItem(struct numtl_s *mtl,struct nurndritem_s *item);
static void NuMtlRender3d(void);
static void NuMtlRenderDynamic2d3d(void);
static void NuMtlRenderOT(s32 begin,s32 end);
static void NuMtlRenderFaceOn();
static void NuMtlRenderGlass(void);
static void NuMtlRenderWater(void);
static void NuMtlRenderSten(void);
static void NuMtlClearGlassList(void);
static void NuMtlRenderUpd(void);

//NGC MATCH
static void NuMtlCreateDefault(void) {
    struct numtl_s* mtl;

    mtl = NuMtlCreate(1);

    numtl_white = mtl;

    mtl->attrib.cull = 2;
    mtl->attrib.zmode = 0;
    mtl->attrib.alpha = 0;

    mtl->diffuse.r = 1.0f;
    mtl->diffuse.g = 1.0f;
    mtl->diffuse.b = 1.0f;
    mtl->alpha = 1.0f;

    mtl->K = 0;
    mtl->L = 0;
    NuMtlUpdate(numtl_white);
}

//NGC MATCH
void NuMtlInit(void) {
  if (initialised != 0) {
    NuMtlClose();
  }
  smlist = NULL;
#ifdef PORT
  smw_ver++;
#endif
  initialised = 1;
  NuMtlCreateDefault();
  return;
}

//NGC MATCH
void NuMtlClose(void) {
  struct nusysmtl_s *sm;
  struct nusysmtl_s *next;

    if (initialised != 0) {
        sm = smlist;
        while (sm != NULL) {
            next = sm->next;
            NuMtlDestroy(&sm->mtl);
            sm = next;
        }
        initialised = 0;
    }
    return;
}

//NGC MATCH
struct numtl_s* NuMtlCreate(s32 mode) {
  void *malloc_x();
  struct nusysmtl_s *sm;
  struct nusysmtl_s *ret;
  s32 i;

    sm = NULL;
    for (i = 0; i < mode; i++) {
      ret = (struct nusysmtl_s *)malloc_x(0x6c);
      memset(ret,0,0x6c);
      (ret->mtl).alpha = 1.0f;

      //(ret->mtl).attrib = ((ret->mtl).attrib & 0xcfffffff | 0x20000000);
      (ret->mtl).attrib.filter = 2;

      NuMtlInsert(ret);
      (ret->mtl).next = &sm->mtl;
      nummtls++;
      sm = ret;
    }

  return &ret->mtl;
}

//NGC MATCH
void NuMtlDestroy(struct numtl_s* mtl) {
    void free_x();
    struct nusysmtl_s* sm = (struct nusysmtl_s*)mtl; // r31
    struct nusysmtl_s* next; //unused?

    if (sm->mtl.tid != 0) {
        NuTexUnRef(sm->mtl.tid);
    }
    if (sm->geom2d != NULL) {
        NuGeomDestroy(sm->geom2d->geom);
    }
    if (sm->geom3d != NULL) {
        NuGeomDestroy(sm->geom3d->geom);
    }
    NuMtlRemove(sm);
    free_x(mtl);
    nummtls -= 1;
    return;
}

s32 NuMtlNum(void) {
  return nummtls;
}

//NGC MATCH
struct numtl_s * NuMtlGet(s32 id) {
    s32 i;
    struct numtl_s *mtl;
  struct nusysmtl_s *sm;

  mtl = NULL;
  sm = smlist;
  if ((id < nummtls)) {
    for (i = 0; i < id; i++) {
        sm = sm->next;
    };
    mtl = sm;
  }
  return mtl;
}

//NGC MATCH
struct numtl_s * NuMtlRead(s32 fh) {
  struct numtl_s *mtl;

  mtl = NuMtlCreate(1);
  NuFileRead(fh,mtl,0x54);
#ifdef PORT
  port_fix_numtl(mtl);
#endif
  return mtl;
}

static void NuMtlInsert(struct nusysmtl_s* sm) {
  s32 sid;
  s32 lsid;
  struct nusysmtl_s *last;
  struct nusysmtl_s *list;

  last = NULL;
  list = smlist;

  sid = (sm->mtl).alpha_sort * 0x10000 + (sm->mtl).tid;
#ifdef PORT
  smw_ver++;
#endif
  sm->next = NULL;
  sm->last = NULL;

  for (; list != NULL; last = list, list = list->next) {
    lsid = (list->mtl).alpha_sort * 0x10000 + (list->mtl).tid;
    if (lsid <= sid)
        break;
  }

  if (last != NULL) {
    sm->last = last;
    sm->next = last->next;
    last->next = sm;
  }
  else {
    sm->next = smlist;
    smlist = sm;
  }
  if (sm->next != NULL) {
    sm->next->last = sm;
  }
}

//NGC MATCH
void NuMtlRemove(struct nusysmtl_s *sm) {
#ifdef PORT
  smw_ver++;
#endif
  if (sm->last != NULL) {
    sm->last->next = sm->next;
  }
  else {

    smlist = sm->next;
  }
  if (sm->next == NULL) {
    return;
  }
  sm->next->last = sm->last;
  return;
}

void NuMtlUpdate(struct numtl_s *mtl)

{
  return;
}

//NGC MATCH
void NuMtlSetStencilRender(enum nustencilmode_e mode) {
  stencil_mode = mode;
  return;
}

//NGC MATCH
void NuMtlAddRndrItem(struct numtl_s *mtl,struct nurndritem_s *item) {
    struct nusysmtl_s* sm; //
    struct nuotitem_s* oti;
    struct nustenitem_s *steni;
    struct nuwateritem_s *wateri;
    struct nugeomitem_s* geomitem;
    struct nusysmtl_s* sysmtl;

    sysmtl = (struct nusysmtl_s*)mtl;
    geomitem = (struct nugeomitem_s*)item;

      if (stencil_mode != NUSTENCIL_NOSTENCIL) {
            steni = &stenitem[stenitem_cnt];
            steni->hdr = item;
            steni->mtl = mtl;
            steni->type = stencil_mode;

            if (stenitem_cnt != 0) {
              stenitem[stenitem_cnt + -1].next = steni;
            }
            stenitem_cnt++;
      }
      else {
                if ((geomitem->hShader == 3) || (geomitem->hShader == 0x21)) {
                  NuMtlAddGlassItem(mtl,item);
                }
                else {
                          if ((geomitem->hShader == 1) || (geomitem->hShader == 0x1b)) {
                          if (wateritem_cnt < 0x200) {
                            wateri = &wateritem[wateritem_cnt];
                            wateri->hdr = item;
                            wateri->mtl = mtl;
                          }
                          else {
                            NuErrorProlog("C:/source/crashwoc/code/nu3dx/numtl.c",0x2a7)(
                            "NuMtlAddRndrItem: Exceeded maximum number of water items in render queue!");
                          }
                          if (wateritem_cnt != 0) {
                            wateritem[wateritem_cnt + -1].next = wateri;
                          }
                          wateritem_cnt++;
                        }
                         else {
                            if (((mtl)->attrib.alpha != 0) || (geomitem->geom->mtl->fxid == '\x04')) {
                                    otitem_cnt--;
                                    oti = &otitem[otitem_cnt];
                                    oti->mtl = mtl;
                                    oti->hdr = item;
                                    oti->dist = NuRndrItemDist(item);
                                    NuMtlOTInsert(oti);
                                    return;
                            }
                              geomitem->hdr.next = sysmtl->rndrlist;
#ifdef PORT
                              if (sysmtl->rndrlist == NULL) smw_mark(SMW_R, sysmtl);
#endif
                              sysmtl->rndrlist = item;
                              return;
                          }
                }
      }
  return;
}

//NGC MATCH
void NuMtlAddFaceonItem(struct numtl_s *mtl,struct nurndritem_s *item) {
    struct nusysmtl_s* sm; // unused
    struct nufaceonitem_s *faceoni;
    s32 i;

    faceoni = &faceonitem[--faceonitem_cnt];
    faceoni->hdr = item;
    faceoni->mtl = (struct nusysmtl_s*)mtl;
        for(i = 0; faceonmtllist[i] && faceonmtllist[i]->mtl != faceoni->mtl; i++) {
            if (i > 0x31) {
                NuErrorProlog("C:/source/crashwoc/code/nu3dx/numtl.c",0x2f5)("Out of room for face-ons in the list");
               // i++;
            }
            //if (faceonmtllist[++i] == NULL) goto LAB_800b3084;
        }
        if (faceonmtllist[i] == NULL) {
            faceonmtllist[i] = faceoni;
            faceoni->next = NULL;
            faceonmtl_cnt++;
        } else {
            faceoni->next = faceonmtllist[i];
            faceonmtllist[i] = faceoni;
        }
    return;
}

//NGC MATCH
static void NuMtlOTInsert(struct nuotitem_s *oti) {
  s32 ix;

  ix = (s32)(oti->mtl->mtl).alpha_sort;
  if (0x100 < ix) {
    NuErrorProlog("C:/source/crashwoc/code/nu3dx/numtl.c",0x3e0)("assert");
  }
  if (ot[ix] != NULL) {
    oti->next = ot[ix];
    ot[ix] = oti;
  }
  else {
    ot[ix] = oti;
    oti->next = NULL;
  }
  return;
}

//NGC MATCH
void NuMtlGet2dBuffer(struct numtl_s *mtl,enum nuprimtype_e pt,struct nugeom_s **geomptr,struct nuprim_s **primptr, union variptr_u *ptr,union variptr_u *end) {
  struct nugeom_s *g;
  struct nuprim_s *prim;
    struct nusysmtl_s* sm;

  sm = (struct nusysmtl_s *)mtl;
  NuMemSetExternal(ptr,end);
  if (sm->geom2d == NULL) {
    sm->geom2d = (struct nugeomitem_s *)NuMemAlloc(0x24);
    memset(sm->geom2d,0,0x24);
    (sm->geom2d->hdr).type = NURNDRITEM_GEOM2D;
    (sm->geom2d->hdr).flags = 0;
    g = NuGeomCreate();
    sm->geom2d->geom = g;
#ifdef PORT
    smw_mark(SMW_D, sm);
#endif
    NuGeomCreateVB(sm->geom2d->geom,0x400,NUVT_TLTC1,1);
    sm->geom2d->geom->vtxcnt = 0;
  }
  g = sm->geom2d->geom;
  prim = g->prim;
  if (prim != NULL) {
    while (prim->type != pt) {
      prim = prim->next;
      if (prim == NULL) goto LAB_800b3234;
    }
    if (prim != NULL) goto LAB_800b325c;
  }
LAB_800b3234:
  prim = NuPrimCreate(0x400,pt);
  NuGeomAddPrim(g,prim);
  prim->cnt = 0;
LAB_800b325c:
  if (g != NULL) {
    *geomptr = g;
  }
  if (prim != NULL) {
    *primptr = prim;
  }
  NuMemSetExternal(NULL,NULL);
  return;
}

//NGC MATCH
void NuMtlGet3dBuffer(struct numtl_s *mtl,enum nuprimtype_e pt,struct nugeom_s **geomptr,struct nuprim_s **primptr, union variptr_u *ptr,union variptr_u *end) {
  struct nugeom_s *geom;
  struct nuprim_s *prim;
    struct nusysmtl_s* sm; //

    sm = (struct nusysmtl_s *)mtl;

  NuMemSetExternal(ptr,end);
  if (sm->geom3d == NULL) {
    sm->geom3d = NuMemAlloc(0x24);;
    memset(sm->geom3d,0,0x24);
    (sm->geom3d->hdr).type = NURNDRITEM_GEOM3D;
    (sm->geom3d->hdr).flags = 0;
    geom = NuGeomCreate();
    sm->geom3d->geom = geom;
#ifdef PORT
    smw_mark(SMW_D, sm);
#endif
    NuGeomCreateVB(sm->geom3d->geom,0xc00,NUVT_TC1,1);
    sm->geom3d->geom->vtxcnt = 0;
  }
  geom = sm->geom3d->geom;
  prim = geom->prim;
  if (prim != NULL) {
    while (prim->type != pt) {
      prim = prim->next;
      if (prim == NULL) goto LAB_800b336c;
    }
    if (prim != NULL) goto LAB_800b3394;
  }
LAB_800b336c:
  prim = NuPrimCreate(0xc00,pt);
  NuGeomAddPrim(geom,prim);
  prim->cnt = 0;
LAB_800b3394:
  if (geom != NULL) {
    *geomptr = geom;
  }
  if (prim != NULL) {
    *primptr = prim;
  }
  NuMemSetExternal(NULL,NULL);
  return;
}

#ifdef PORT
void port_msub_begin(int k, int rate);
void port_msub_end(int k);
#define MSUB_B(k, r) port_msub_begin(k, r)
#define MSUB_E(k) port_msub_end(k)
/* PORT diagnostics: CWOC_MTLPASS=1 logs ms/frame of each sub-pass of NuMtlRender */
extern unsigned long long port_prof_now(void);
static unsigned long long mp_t[13], mp_last; static unsigned mp_calls, mp_f0;
static int mp_on = -1, mp_frames;
#define MP(i, call) do { unsigned long long _t = mp_on ? port_prof_now() : 0; call; if (mp_on) mp_t[i] += port_prof_now() - _t; } while (0)
#else
#define MSUB_B(k, r)
#define MSUB_E(k)
#endif
//NGC MATCH
void NuMtlRender(void) {
#ifdef PORT
  extern void port_gx_rec_all(int on);
  unsigned long long mp_w0 = mp_on ? port_prof_now() : 0;
  MP(10, port_gx_rec_all(1)); /* the whole pass recorded for the GX thread */
  {
    extern unsigned port_otskip_hit, port_otskip_n;
    static unsigned calls;
    if (++calls % 1000 == 0) {
      extern void port_log(const char *fmt, ...);
      port_log("mtl: sorted items %u (material kept %u)", port_otskip_n, port_otskip_hit);
      port_otskip_hit = port_otskip_n = 0;
    }
  }
#endif
  DBTimerStart(0x13);
  MSUB_B(0, 1);
  MP(0, NuMtlRender3d());
  MSUB_E(0);
  DBTimerEnd(0x13);
  MSUB_B(6, 1);
  DBTimerStart(0x12);
  DBTimerEnd(0x12);
  DBTimerStart(0x11);
  DBTimerEnd(0x11);
  DBTimerStart(0x10);
  MP(1, NuMtlRenderDynamic2d3d());
  DBTimerEnd(0x10);
  MSUB_E(6);
  MSUB_B(5, 1);
  DBTimerStart(0xf);
  MP(2, NuMtlRenderOT(0,10));
  DBTimerEnd(0xf);
  MSUB_E(5);
  MSUB_B(6, 1);
  DBTimerStart(0xe);
  MP(3, NuMtlRenderFaceOn());
  DBTimerEnd(0xe);
  DBTimerStart(0xc);
  MP(4, NuMtlRenderSten());
  DBTimerEnd(0xc);
  DBTimerStart(0xb);
  MP(5, NuMtlRenderGlass());
  DBTimerEnd(0xb);
  DBTimerStart(10);
  MP(6, NuMtlRenderWater());
  DBTimerEnd(10);
  MSUB_E(6);
  MSUB_B(5, 1);
  DBTimerStart(9);
  MP(7, NuMtlRenderOT(0xb,0x100));
  DBTimerEnd(9);
  MSUB_E(5);
  MSUB_B(6, 1);
  DBTimerStart(8);
  MP(8, DrawStencilShadowQuad());
  DBTimerEnd(8);
  DBTimerStart(7);
  MP(9, NuMtlRenderUpd());
  DBTimerEnd(7);
  MSUB_E(6);
#ifdef PORT
  MP(11, port_gx_rec_all(0));
  if (mp_on > 0) { mp_t[12] += port_prof_now() - mp_w0; mp_calls++; }
  if (mp_on < 0) mp_on = getenv("CWOC_MTLPASS") != NULL;
  if (mp_on && ++mp_frames == 300) {
    extern int port_frame_count(void);
    int nf = port_frame_count() - (int)mp_f0; if (nf <= 0) nf = 1;
    mp_f0 = (unsigned)port_frame_count();
    extern void port_log(const char *fmt, ...);
    static const char *nm[13] = {"3d", "dyn", "ot0", "faceon", "sten", "glass", "water", "ot1", "shadq", "upd", "recon", "recoff", "total"};
    char b[500]; int n = 0, k;
    for (k = 0; k < 13; k++) { n += snprintf(b + n, sizeof(b) - n, " %s %.2f", nm[k], mp_t[k] / 1000.0 / nf); mp_t[k] = 0; }
    port_log("mtlpass ms/frame (%u calls in %d frames):%s", mp_calls, nf, b);
    mp_calls = 0;
    mp_frames = 0;
  }
#endif
  return;
}

//NGC MATCH
static void NuMtlRender3d(void) {
  struct nusysmtl_s *sm;
  struct nurndritem_s *ri;

#ifdef PORT
  /* GX thread: record this pass's GX calls (port/src/gx_rec.inc) */
  extern void port_gx_rec_scope(int on);
  port_gx_rec_scope(1);
#endif
  GS_SetAlphaCompare(7,0);
#ifdef PORT
  {
  const int smw = smw_on();
  if (smw_mode == 2) smw_verify(SMW_R);
  for (sm = smw ? smw_first(SMW_R) : smlist; sm != NULL; sm = smw ? smw_next(SMW_R) : sm->next) {
#else
  for (sm = smlist; sm != NULL; sm = sm->next) {
#endif
    if (((sm->mtl).L == '\0') && (sm->rndrlist != NULL)) {
      MSUB_B(1, 4);
#ifdef PORT
      extern int port_ablate(void);
      if (port_ablate() != 8) /* measurement only */
#endif
      {
      NuTexSetTexture(0,(sm->mtl).tid);
      NuMtlSetRenderStates(&sm->mtl);
      NuTexSetTextureStates(&sm->mtl);
      }
      MSUB_E(1);
      for (ri = sm->rndrlist; ri != NULL; ri = ri->next) {
#ifdef PORT
        /* PORT: the item walk is memory-latency bound (the first touch of each
         * item's geom costs most of SetupShaders on the Vita): start loading the
         * next item's header and the following item's geom/matrix early */
        {
          struct nurndritem_s *nx = ri->next;
          if (nx != NULL) {
            if (nx->next != NULL) __builtin_prefetch(nx->next);
            if (nx->type == NURNDRITEM_GEOM3D || nx->type == NURNDRITEM_SKIN3D2) {
              __builtin_prefetch(((struct nugeomitem_s *)nx)->geom);
              __builtin_prefetch(((struct nugeomitem_s *)nx)->mtx);
            }
          }
        }
#endif
        MSUB_B(7, 8);
        NuRndrItem(ri);
        MSUB_E(7);
      }
      sm->rndrlist = NULL;
    }
#ifdef PORT
    if (smw && sm->rndrlist == NULL) smw_drop(SMW_R);
#endif
  }
#ifdef PORT
  }
#endif
  GS_SetAlphaCompare(7,0);
#ifdef PORT
  port_gx_rec_scope(0);
#endif
  return;
}

//NGC MATCH
static void NuMtlRenderDynamic2d3d(void) {
  struct nuprim_s *prim;
  struct nusysmtl_s *sm;
  struct nugeomitem_s *item;

  GS_SetAlphaCompare(7,0);
  sm = smlist;
  GS_SetZCompare(1,0,GX_LEQUAL);
#ifdef PORT
  {
  const int smw = smw_on();
  if (smw_mode == 2) smw_verify(SMW_D);
  for (sm = smw ? smw_first(SMW_D) : smlist; sm != NULL; sm = smw ? smw_next(SMW_D) : sm->next) {
#else
  for (; sm != NULL; sm = sm->next) {
#endif
    if ((sm->geom3d != NULL) && (sm->geom3d->geom->vtxcnt != 0)) {
      NuTexSetTexture(0,(sm->mtl).tid);
      NuMtlSetRenderStates(&sm->mtl);
      NuTexSetTextureStates(&sm->mtl);
      item = sm->geom3d;
      NuRndrItem(&item->hdr);
      item->geom->vtxcnt = 0;
      for (prim = item->geom->prim; prim != NULL; prim = prim->next) {
        prim->cnt = 0;
      }
    }
    if ((sm->geom2d != NULL) && (sm->geom2d->geom->vtxcnt != 0)) {
      NuTexSetTexture(0,(sm->mtl).tid);
      NuMtlSetRenderStates(&sm->mtl);
      NuTexSetTextureStates(&sm->mtl);
      item = sm->geom2d;
      GS_EnableLighting(0);
      GS_SetZCompare(1,0,GX_LEQUAL);
      GS_SetAlphaCompare(7,0);
      NuRndrItem(&item->hdr);
      item->geom->vtxcnt = 0;
      for (prim = item->geom->prim; prim != NULL; prim = prim->next) {
        prim->cnt = 0;
      }
    }
  }
#ifdef PORT
  }
#endif
  return;
}

//NGC MATCH
#ifdef PORT
unsigned port_otskip_hit, port_otskip_n;
#endif
static void NuMtlRenderOT(s32 begin,s32 end) {
  struct nuotitem_s *oti;
  s32 i;
#ifdef PORT
  static int otskip = -1;
  struct nusysmtl_s *ot_prev = NULL;
  extern int port_ablate(void);
  if (otskip < 0) otskip = !(getenv("CWOC_OTSKIP") && getenv("CWOC_OTSKIP")[0] == '0');
  if (port_ablate() == 7) { /* measurement only: the sorted passes left out */
    for (i = begin; i <= end; i++) ot[i] = NULL;
    return;
  }
#endif

  GS_SetAlphaCompare(7,0);
    for (i = begin; i <= end; i++) {
      for (oti = ot[i]; oti != NULL; oti = oti->next) {
#ifdef PORT
        /* PORT: consecutive sorted items of the same material set it up once,
         * as the static pass does for a whole material list (the per-item z
         * and alpha compare of the L branch are still set). CWOC_OTSKIP=0: off */
        port_otskip_n++;
        if (otskip && oti->mtl == ot_prev) {
          port_otskip_hit++;
          if ((oti->mtl->mtl).L != '\0') {
            GS_SetZCompare(1,1,GX_LEQUAL);
            GS_SetAlphaCompare(3,0xf7);
          }
          NuRndrItem(oti->hdr);
          continue;
        }
        ot_prev = oti->mtl;
#endif
        if ((oti->mtl->mtl).L == '\0') {
          NuTexSetTexture(0,(oti->mtl->mtl).tid);
          NuMtlSetRenderStates(&oti->mtl->mtl);
          NuTexSetTextureStates(&oti->mtl->mtl);
          NuRndrItem(oti->hdr);
        }
        else {
          NuTexSetTexture(0,(oti->mtl->mtl).tid);
          NuMtlSetRenderStates(&oti->mtl->mtl);
          NuTexSetTextureStates(&oti->mtl->mtl);
          GS_SetZCompare(1,1,GX_LEQUAL);
          GS_SetAlphaCompare(3,0xf7);
          NuRndrItem(oti->hdr);
        }
      }
      ot[i] = NULL;
    }
  return;
}

//NGC MATCH
static void NuMtlRenderFaceOn() {
    s32 processed_count = 0;
    struct nufaceonitem_s* cur_list;
    struct numtx_s rotation;
    struct numtx_s itemmtx;
    struct numtx_s faceonmtx;
    float w;
    float h;
    float r;
    float g;
    float b;
    float a;
    struct nuvec_s vertex_transformed;
    struct nuvec_s faceon_point_rotated;
    struct nuvec_s faceon_world_pos;
    struct nuvec_s vtxpos;
    struct nugeomitem_s* list_geomitem;
    struct nufaceongeom_s* fop;
    s32 faceon_count;
    struct nufaceon_s* faceon_list;
    struct nugeomitem_s* item;

    ResetShaders();
    SetVertexShader(0x142);
    GS_LoadWorldMatrixIdentity();

    for (; processed_count < faceonmtl_cnt; processed_count++) {
        cur_list = faceonmtllist[processed_count];

        if (cur_list->mtl->mtl.L == 0) {
            NuTexSetTexture(0, cur_list->mtl->mtl.tid);
            NuMtlSetRenderStates(&cur_list->mtl->mtl);
            NuTexSetTextureStates(&cur_list->mtl->mtl);
            GS_SetAlphaCompare(4, 0);
            GS_SetZCompare(1, 1, 3);
        } else {
            NuTexSetTexture(0, cur_list->mtl->mtl.tid);
            NuMtlSetRenderStates(&cur_list->mtl->mtl);
            NuTexSetTextureStates(&cur_list->mtl->mtl);
            GS_SetZCompare(1, 0, 3);
            GS_SetAlphaCompare(3, 0xf7);
        }

         //nufaceonitem_s::hdr is probably a nugeomitem_s*
         //TODO: remove this cast
        itemmtx = *((struct nugeomitem_s*)cur_list->hdr)->mtx;

        for (; cur_list != NULL; cur_list = cur_list->next) {
            item = ((struct nugeomitem_s*)cur_list->hdr);
            // get rotation matrix and zero out translation
            rotation = *item->mtx;
            rotation._30 = 0.0f;
            rotation._31 = 0.0f;
            rotation._32 = 0.0f;
            list_geomitem = (struct nugeomitem_s*)cur_list->hdr;
            fop = (struct NuFaceOnGeom*)list_geomitem->geom;


            for (; fop != NULL; fop = fop->next) {
                int i;
                faceon_count = fop->nfaceons;
                faceon_list = fop->faceons;
                GS_DrawQuadListBeginBlock(faceon_count * 4, 0);

                for (i = 0; i < faceon_count; i++, faceon_list += 1) {
                    w = faceon_list->width * 0.5f;  //30
                    h = faceon_list->height * 0.5f; //31


                    NuVecMtxRotate(&faceon_point_rotated, &faceon_list->point, &rotation);

                    NuVecAdd(&faceon_world_pos, &faceon_point_rotated,
                        (struct nuvec_s*)&item->mtx->_30);


                    NuMtxCalcCheapFaceOn(&faceonmtx, &faceon_world_pos);

                    vtxpos.x = -w;
                    vtxpos.y = h;
                    vtxpos.z = 0.0f;

                    NuVecMtxTransform(&vertex_transformed, &vtxpos, &faceonmtx);

                    //Color is defined ARGB?
                    GS_SetQuadListRGBA((faceon_list->colour >> 16) & 0xff,
                             (faceon_list->colour >> 8) & 0xff,
                             faceon_list->colour & 0xff,
                             (faceon_list->colour >> 24) & 0xff);
                    GS_DrawQuadListSetVert(&vertex_transformed, 0.0f, 0.0f);

                    vtxpos.x = w;
                    vtxpos.y = h;
                    vtxpos.z = 0.0f;
                    NuVecMtxTransform(&vertex_transformed, &vtxpos, &faceonmtx);
                    GS_DrawQuadListSetVert(&vertex_transformed, 1.0f, 0.0f);

                    vtxpos.x = w;
                    vtxpos.y = -h;
                    vtxpos.z = 0.0f;
                    NuVecMtxTransform(&vertex_transformed, &vtxpos, &faceonmtx);
                    GS_DrawQuadListSetVert(&vertex_transformed, 1.0f, 1.0f);

                    vtxpos.x = -w;
                    vtxpos.y = -h;
                    vtxpos.z = 0.0f;
                    NuVecMtxTransform(&vertex_transformed, &vtxpos, &faceonmtx);

                    GS_DrawQuadListSetVert(&vertex_transformed, 0.0f, 1.0f);
                }
                GS_DrawQuadListEndBlock();
            }
        }

        faceonmtllist[processed_count] = 0;
    }
}

//NGC MATCH
static void NuMtlRenderGlass(void) {
  s32 i;
  struct nuotitem_s *oti;

  oti = dynamic_glass_items;
  i = 0;
  if (dynamic_glass_item_cnt > 0) {
    NudxFw_MakeBackBufferCopy(force_glass_screencopy_enable);
      for (; i < dynamic_glass_item_cnt; i++) {
        NuTexSetTexture(0,(oti->mtl->mtl).tid);
        NuMtlSetRenderStates(&oti->mtl->mtl);
        NuTexSetTextureStates(&oti->mtl->mtl);
        NuRndrItem(oti->hdr);
        oti = oti->next;
      }
    NuMtlClearGlassList();
  }
  return;
}

//NGC MATCH
static void NuMtlRenderWater(void) {
  s32 i;
  struct nustenitem_s *wateri;

  wateri = (struct nustenitem_s *)wateritem;
  if (0 < wateritem_cnt) {
    i = 0;
    NudxFw_MakeBackBufferCopy(1);
      for (; i < wateritem_cnt; i++) {
        NuTexSetTexture(0,(wateri->mtl->mtl).tid);
        NuMtlSetRenderStates(&wateri->mtl->mtl);
        NuTexSetTextureStates(&wateri->mtl->mtl);
        NuRndrItem(wateri->hdr);
        wateri = wateri->next;
      }
  }
  wateritem_cnt = 0;
  return;
}

//NGC MATCH
static void NuMtlRenderSten(void) {
  struct nustenitem_s *steni;
  s32 i;

   steni = stenitem;
  GS_SetAlphaCompare(4,0);
  i = 0;
  NudxFw_SetRenderState(0x7d,1);
  NudxFw_SetRenderState(0x46,0x207);
  NudxFw_SetRenderState(0x44,0x1e00);
  NudxFw_SetRenderState(0x7e,0x1e00);
  NudxFw_SetRenderState(0x47,1);
  NudxFw_SetRenderState(0x48,0xffffffff);
  NudxFw_SetRenderState(0x49,0xffffffff);
  IsStencil = 1;
    for (; i < stenitem_cnt; i++) {
          if (steni->type == 1) {
            GS_EnableLighting(0);
            GS_SetMaterialSourceEmissive(1);
            NuTexSetTexture(0,0);
            GS_SetBlendSrc(1,1,0);
          }
          else {
            NuTexSetTexture(0,(steni->mtl->mtl).tid);
            NuMtlSetRenderStates(&steni->mtl->mtl);
            NuTexSetTextureStates(&steni->mtl->mtl);
          }
          if (steni->type == 1) {
            NudxFw_SetRenderState(0x45,0x1e01);
            NuRndrItem(steni->hdr);
          }
          steni = steni->next;
    }
  stenitem_cnt = 0;
  GS_EnableLighting(1);
  NudxFw_SetRenderState(0x7d,0);
  IsStencil = 0;
  return;
}

//NGC MATCH
static void NuMtlAddGlassItem(struct numtl_s *mtl,struct nurndritem_s *item) {
  struct nuotitem_s *tail;

  if (0x40 < dynamic_glass_item_cnt) {
    NuErrorProlog("C:/source/crashwoc/code/nu3dx/numtl.c",0x980)("Too many dynamic glass items");
  }
  if (dynamic_glass_item_cnt < 0x40) {
    tail = &dynamic_glass_items[dynamic_glass_item_cnt];
    tail->hdr = item;
    tail->mtl = (struct nusysmtl_s *)mtl;
    tail->dist = 0.0f;
    if (0 < dynamic_glass_item_cnt) {
      dynamic_glass_items[dynamic_glass_item_cnt + -1].next = tail;
    }
    dynamic_glass_item_cnt++;
  }
  return;
}

//NGC MATCH
static void NuMtlClearGlassList(void) {
  memset(dynamic_glass_items,0,0x400);
  dynamic_glass_item_cnt = 0;
  return;
}

//NGC MATCH
static void NuMtlRenderUpd(void) {
  faceonitem_cnt = 0x200;
  faceonmtl_cnt = 0;
  otitem_cnt = 0x7e8;
  NuTexSetTexture(0,0);
  return;
}

//NGC MATCH
void NuMtlSetRenderStates(struct numtl_s *mtl) {
    struct _D3DMATERIAL8 d3dmtl;

    d3dmtl.Diffuse.r = (mtl->diffuse).r;
    d3dmtl.Diffuse.g = (mtl->diffuse).g;
    d3dmtl.Diffuse.b = (mtl->diffuse).b;
    d3dmtl.Diffuse.a = mtl->alpha;

    d3dmtl.Ambient.r = (mtl->ambient).r;
    d3dmtl.Ambient.g = (mtl->ambient).g;
    d3dmtl.Ambient.b = (mtl->ambient).b;
    d3dmtl.Ambient.a = d3dmtl.Diffuse.a;

    if (mtl->attrib.lighting == 2) {
        d3dmtl.Emissive.r = mtl->diffuse.r;
        d3dmtl.Emissive.g = mtl->diffuse.g;
        d3dmtl.Emissive.b = mtl->diffuse.b;
        d3dmtl.Emissive.a = d3dmtl.Diffuse.a;
    } else {
        d3dmtl.Emissive.r = mtl->ambient.r;
        d3dmtl.Emissive.g = mtl->ambient.g;
        d3dmtl.Emissive.b = mtl->ambient.b;
        d3dmtl.Emissive.a = d3dmtl.Diffuse.a;
    }
    d3dmtl.Power = mtl->power;
    GS_SetMaterial(&d3dmtl);

    if (mtl->attrib.alpha == 0) {
        GS_SetBlendSrc(1,1,0);
        GS_SetAlphaCompare(7,0);
    } else if (mtl->attrib.alpha == 1) {
        GS_SetBlendSrc(1,4,5);
        GS_SetAlphaCompare(4,0);
    } else if (mtl->attrib.alpha == 2) {
        GS_SetBlendSrc(1,4,1);
        GS_SetAlphaCompare(4,0);
    } else if (mtl->attrib.alpha == 3) {
        GS_SetBlendSrc(1,0,3);
        GS_SetAlphaCompare(4,0);
    }

    GS_SetAlphaCompare(4,0);
    NudxFw_SetRenderState(0x80,0);

    if (mtl->attrib.zmode == 0) {
        GS_SetZCompare(1,1,GX_LEQUAL);
    }

    if (mtl->attrib.zmode == 1) {
        GS_SetZCompare(1,0,GX_LEQUAL);
    }

    if (mtl->attrib.zmode == 2) {
        GS_SetZCompare(1,1,GX_ALWAYS);
    }

    if (mtl->attrib.zmode == 3) {
        GS_SetZCompare(0,0,GX_ALWAYS);
    }

    IsObjLit = 0;
    if (mtl->attrib.lighting == 0) {
        GS_EnableLighting(1);
        GS_EnableSpecular(0);
        IsObjLit = 1;
    }

    if (mtl->attrib.lighting == 1) {
        GS_EnableLighting(1);
        GS_EnableSpecular(1);
        IsObjLit = 2;
    }

    if (mtl->attrib.lighting == 2) {
        GS_EnableLighting(0);
    }

    if (mtl->attrib.colour == 0) {
        GS_EnableColorVertex(0);
        GS_SetMaterialSourceAmbient(0);
        GS_SetMaterialSourceEmissive(0);
    }

    if (mtl->attrib.colour == 1) {
        GS_EnableColorVertex(1);
        GS_SetMaterialSourceAmbient(1);
        if (mtl->attrib.lighting == 2) {
            GS_SetMaterialSourceEmissive(1);
        } else {
            GS_SetMaterialSourceEmissive(0);
        }
    }
    return;
}

//NGC MATCH
void NuMtlAnimate(float timestep) {
    static f32 sinetime = 0.0f;
    struct nusysmtl_s *smtl;

    sinetime = sinetime + timestep;
    smtl = smlist;
    if (smlist == NULL) {
        return;
    }
    for (; smtl != NULL; smtl = smtl->next) {
        if ((*(s32*)&smtl->mtl.K & 0xFF) != 0) {
            if ((*(s32*)&smtl->mtl.K & 0xF0) == 0x20) {
                (smtl->mtl).du = (smtl->mtl).su * timestep;
            }
            if ((*(s32*)&smtl->mtl.K & 0xf) == 2) {
                (smtl->mtl).dv = (smtl->mtl).sv * timestep;
            }
        }
    }
    return;
}

//NGC MATCH
#ifdef PORT
/* PORT: one geom of NuMtlUVAnimation, as the original's loop body; NuAnimUV
 * (nugobj.c) calls it for a cached list of the geoms it can change. */
int port_uv_geom_animated(struct nugeom_s *geom) {
    s32 k = *(s32*)&geom->mtl->K;
    return ((k & 0xf0) == 0x20 || (k & 0xf) == 2) && geom->vtxtype == NUVT_TC1;
}

void NuMtlUVAnimGeom(struct nugeom_s* geom) {
    s32 numvts;
    float du;
    float dv;
    struct nuvtx_tc1_s* vt1;
    s32 i;

    if ((*(s32*)&geom->mtl->K & 0xf0) == 0x20) {
        du = geom->mtl->du;
    } else {
        if ((*(s32*)&geom->mtl->K & 0xf) != 2)
            return;
        du = 0.0f;
    }
    if ((*(s32*)&geom->mtl->K & 0xf) == 2) {
        dv = geom->mtl->dv;
    } else {
        dv = 0.0f;
    }

    if ((dv != 0.0f) && (du != 0.0f)) {
        if (geom->vtxtype == NUVT_TC1) {
            numvts = geom->vtxcnt;
            vt1 = (struct nuvtx_tc1_s*)geom->hVB;
            for (i = 0; i < numvts; i++) {
                vt1[i].tc[0] = vt1[i].tc[0] + du + du;
                vt1[i].tc[1] = vt1[i].tc[1] + dv + dv;
            }
        }
    } else if ((dv == 0.0f) && (du != 0.0f)) {
        if ((geom->vtxtype == NUVT_TC1)) {
            numvts = geom->vtxcnt;
            vt1 = (struct nuvtx_tc1_s*)geom->hVB;
            for (i = 0; i < numvts; i++) {
                vt1[i].tc[0] = vt1[i].tc[0] + du + du;
            }
        }
    } else if ((dv != 0.0f) && (du == 0.0f)) {
        if (geom->vtxtype == NUVT_TC1) {
            numvts = geom->vtxcnt;
            vt1 = (struct nuvtx_tc1_s*)geom->hVB;
            for (i = 0; i < numvts; i++) {
                vt1[i].tc[1] = vt1[i].tc[1] + dv + dv;
            }
        }
    }
}

void NuMtlUVAnimation(struct nugobj_s* gobj) {
    struct nugeom_s* geom;

    for (geom = gobj->geom; geom != NULL; geom = geom->next) {
        NuMtlUVAnimGeom(geom);
    }
}
#else
void NuMtlUVAnimation(struct nugobj_s* gobj) {
    struct nugeom_s* geom;
    s32 numvts;
    float du;
    float dv;
    struct nuvtx_tc1_s* vt1;
    s32 i;

    for (geom = gobj->geom; geom != NULL; geom = geom->next) {
        if ((*(s32*)&geom->mtl->K & 0xf0) == 0x20) {
            du = geom->mtl->du;
        } else {
            if ((*(s32*)&geom->mtl->K & 0xf) != 2)
                continue;
            du = 0.0f;
        }
        if ((*(s32*)&geom->mtl->K & 0xf) == 2) {
            dv = geom->mtl->dv;
        } else {
            dv = 0.0f;
        }

        if ((dv != 0.0f) && (du != 0.0f)) {
            if (geom->vtxtype == NUVT_TC1) {
                numvts = geom->vtxcnt;
                vt1 = (struct nuvtx_tc1_s*)geom->hVB;
                for (i = 0; i < numvts; i++) {
                    vt1[i].tc[0] = vt1[i].tc[0] + du + du;
                    vt1[i].tc[1] = vt1[i].tc[1] + dv + dv;
                }
            }
        } else if ((dv == 0.0f) && (du != 0.0f)) {
            if ((geom->vtxtype == NUVT_TC1)) {
                numvts = geom->vtxcnt;
                vt1 = (struct nuvtx_tc1_s*)geom->hVB;
                for (i = 0; i < numvts; i++) {
                    vt1[i].tc[0] = vt1[i].tc[0] + du + du;
                }
            }
        } else if ((dv != 0.0f) && (du == 0.0f)) {
            if (geom->vtxtype == NUVT_TC1) {
                numvts = geom->vtxcnt;
                vt1 = (struct nuvtx_tc1_s*)geom->hVB;
                for (i = 0; i < numvts; i++) {
                    vt1[i].tc[1] = vt1[i].tc[1] + dv + dv;
                }
            }
        }
    }
}
#endif

//NGC MATCH
void NuMtlClearOt(void) {
    memset(&ot, 0, 0x404);
}
