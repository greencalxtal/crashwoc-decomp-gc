#include "gcutscn.h"

#include <stdio.h>
#include <string.h>

#include "../numath/nuquat.h"
#ifdef PORT
/* float arguments: must be prototyped for ARM/x86 calling conventions */
struct nuanimdata_s; struct nuanimdata2_s; struct nuanimtime_s;
void NuAnimDataCalcTime(struct nuanimdata_s *animdata, float time, struct nuanimtime_s *atime);
void NuAnimData2CalcTime(struct nuanimdata2_s *animdata, float time, struct nuanimtime_s *atime);
#endif


extern const struct numtx_s numtx_identity;
extern s32 set_cutscenecammtx;
extern struct numtx_s cutscenecammtx;
error_func *NuDebugMsgProlog(char *file, s32 line);

typedef void (*NuCutScnCharacterCreateDataFn)(struct NUGCUTCHAR_s *, struct instNUGCUTCHAR_s *, union variptr_u *);
typedef void (*NuCutScnCharacterRndr)(struct instNUGCUTSCENE_s *, struct NUGCUTSCENE_s *, struct instNUGCUTCHAR_s *, struct NUGCUTCHAR_s *, float);
typedef void (*NuCutScnFindCharacters)(struct NUGCUTSCENE_s *);
typedef void (*NuCutScnRigidCollisionCheckFn)(struct NUGCUTRIGID_s *, struct numtx_s *);

NuCutScnCharacterCreateDataFn NuCutSceneCharacterCreateData;
NuCutScnCharacterRndr NuCutSceneCharacterRender;
NuCutScnFindCharacters NuCutSceneFindCharacters;
NuCutScnRigidCollisionCheckFn NuCutSceneRigidCollisionCheck;

#ifndef PORT
static
#endif
s32 do_cameras = 1;
#ifndef PORT
static
#endif
s32 do_rigids = 1;
#ifndef PORT
static
#endif
s32 do_chars = 1;
#ifndef PORT
static
#endif
s32 do_locator = 1;

#ifndef PORT
static
#endif
void instNuGCutSceneUpdate(struct instNUGCUTSCENE_s *icutscene, s32 paused);
static void instNuGCutSceneRender(struct instNUGCUTSCENE_s *icutscene);
#ifndef PORT
static
#endif
void instNuGCutSceneStart(struct instNUGCUTSCENE_s *icutscene);
static void instNuGCutSceneEnd(struct instNUGCUTSCENE_s *icutscene);
static void NuGCutCamsSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset);
static void NuGCutLocatorSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset);
static void NuGCutRigidSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset);
static void NuGCutCharSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset);
static void NuGCutTriggerSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset);
static void instNuGCutSceneCalculateCentre(struct instNUGCUTSCENE_s *icutscene, struct numtx_s *mtx);
#ifndef PORT
static
#endif
void NuGCutLocatorSysFixUp(struct NUGCUTLOCATORSYS_s *locatorsys);
#ifndef PORT
static
#endif
void NuGCutRigidSysFixUp(struct NUGCUTSCENE_s *cutscene, struct nugscn_s *scene);
static void NuGCutCharSysFixUp(struct NUGCUTSCENE_s *cutscene);
static void NuGCutTriggerSysFixUp(struct NUGCUTSCENE_s *cutscene, struct NUTRIGGERSYS_s *triggersys);
#ifndef PORT
static
#endif
void instNuGCutDebrisLocatorUpdate(struct NUGCUTLOCATORSYS_s *locatorsys, struct instNUGCUTLOCATOR_s *ilocator, struct NUGCUTLOCATOR_s *locator, float current_frame, struct numtx_s *wm);
void instNuGCutLocatorUpdate(struct instNUGCUTSCENE_s *icutscene, struct NUGCUTLOCATORSYS_s *locatorsys, struct instNUGCUTLOCATOR_s *ilocator, struct NUGCUTLOCATOR_s *locator, float current_frame, struct numtx_s *wm);
struct instNUGCUTCAMSYS_s *instNuCGutCamSysCreate(struct NUGCUTCAMSYS_s *cameras, union variptr_u *buff);
void instNuGCutCamSysStart(struct instNUGCUTCAMSYS_s *icamsys, struct NUGCUTCAMSYS_s *camsys);
struct instNUGCUTLOCATORSYS_s *NuCGutLocatorSysCreateInst(struct NUGCUTLOCATORSYS_s *locators, union variptr_u *buff);
static struct instNUGCUTRIGIDSYS_s *instNuCGutRigidSysCreate(struct NUGCUTSCENE_s *cutscene, struct nugscn_s *gscene, union variptr_u *buff);
static struct instNUGCUTCHARSYS_s *instNuCGutCharSysCreate(struct NUGCUTSCENE_s *cutscene, union variptr_u *buff);
struct instNUGCUTTRIGGERSYS_s *instNuCGutTriggerSysCreate(struct NUGCUTSCENE_s *cutscene, struct instNUTRIGGERSYS_s *itriggersys, union variptr_u *buff);
static void instNuGCutLocatorSysStart(struct instNUGCUTLOCATORSYS_s *ilocatorsys, struct NUGCUTLOCATORSYS_s *locatorsys);
#ifndef PORT
static
#endif
void instNuGCutRigidSysStart(struct instNUGCUTRIGIDSYS_s *irigidsys, struct NUGCUTRIGIDSYS_s *rigidsys);
void instNuGCutCharSysRender(struct instNUGCUTSCENE_s *icutscene, float current_frame);
void instNuGCutTriggerSysUpdate(struct instNUGCUTSCENE_s *icutscene, float current_frame);
static void instNuGCutTriggerSysStart(struct instNUGCUTSCENE_s *icutscene);
#ifndef PORT
static
#endif
int StateAnimEvaluate(struct NUSTATEANIM_s *stateanim, u8 *lastix, u8 *newstate, float frame);
static struct NUSTATEANIM_s *StateAnimFixPtrs(struct NUSTATEANIM_s *sanim, s32 address_offset);
#ifndef PORT
static
#endif
void NuGCutRigidCalcMtx(struct NUGCUTRIGID_s *rigid, float current_frame, struct numtx_s *mtx);

//#define ALIGN_ADDRESS(addr, al) (((u32)(addr) + ((u32)al - 1)) & ~((u32)al - 1))
#define ASSIGN_IF_SET(a, b) a = (a == NULL) ? NULL : b
#define ALIGN_ADDRESS(addr, al) (((u32)(addr) + (al - 1)) & ~(al - 1))
#define GET_IF_B_SET(a, b, c) a = (b == NULL) ? NULL : c

// this one is a common known-integer-divisor optimization, where instead
// of using DIV we multiply by some magic constant and then shift by 
// some amount, this particular combination should be equivalent to x/20,
// but the compiler doesn't feel like doing the optimization itself??
#define FAST_DIV_20(num) (((iVar5 - iVar4) * (s32)0xCCCCCCCD) >> 4)

#ifndef PI
#define PI 3.1415927f
#endif
#define TAU 6.2831855f
#define MAX_FIXED_POINT 65536
#define DEG_TO_FIXED_POINT (MAX_FIXED_POINT * (1 / (2 * PI)))
short RO_640460[8];

struct NUGCUTLOCFNDATA_s* locatorfns;
static struct NUGCUTLOCFNDATA_s cutscene_locatorfns[2];
static struct instNUGCUTSCENE_s* active_cutscene_instances;

//PS2
void NuGCutSceneSysInit(struct NUGCUTLOCFNDATA_s *locfndat)
{
  locatorfns = locfndat;
  active_cutscene_instances = NULL;
  return;
}

//PS2
void NuGCutSceneSysUpdate(s32 paused)
{
    struct instNUGCUTSCENE_s* p;
    
    p = active_cutscene_instances;
    while( p != NULL ) {
        if (!p->been_updated_this_frame) {
            instNuGCutSceneUpdate(p, paused);
            p->been_updated_this_frame = 1;
        }
        p = p->next;
    }
    return;
}

//PS2
void NuGCutSceneSysRender(void)
{
    struct instNUGCUTSCENE_s *icutscene;
    
    for(icutscene = active_cutscene_instances; icutscene != NULL; icutscene = icutscene->next) { 
        instNuGCutSceneRender(icutscene);
        icutscene->been_updated_this_frame = 0;
    }
    
    return;
}


#ifdef PORT
/* Byte-swap a .cut memory image (NUGCUTSCENE_s graph) in place, following the
 * same pointers as the *FixPtrs functions below. Stored pointers are addresses
 * in the original layout: 'delta' maps them into the buffer. Bit masks of the
 * anim curves are read byte by byte and stay as they are. */
#define PORT_CUT_PTR(v) ((v) ? (void *)((s32)(v) + delta) : NULL)
#define PORT_S32(f) port_swap32(&(f), 1)
#define PORT_S16(f) port_swap16(&(f), 1)

static void port_swap_cut_stateanim(struct NUSTATEANIM_s *sa, s32 delta) {
    if (sa == NULL || !port_visit_once(sa)) return;
    port_swap32(sa, 3);
    if (sa->frames != NULL && port_visit_once(PORT_CUT_PTR(sa->frames)))
        port_swap32(PORT_CUT_PTR(sa->frames), sa->nchanges);
}

static int port_popcount32(const u8 *m) {
    return __builtin_popcount(m[0]) + __builtin_popcount(m[1]) + __builtin_popcount(m[2]) + __builtin_popcount(m[3]);
}

static void port_swap_cut_animdata2(struct nuanimdata2_s *ad, s32 delta) {
    s32 k, c, total;
    struct nuanimcurve2_s *curves;
    char *flags;
    if (ad == NULL || !port_visit_once(ad)) return;
    PORT_S32(ad->endframe);
    PORT_S16(ad->nnodes);
    PORT_S16(ad->ncurves);
    PORT_S16(ad->nchunks);
    PORT_S16(ad->pad);
    PORT_S32(ad->curves);
    PORT_S32(ad->curveflags);
    PORT_S32(ad->curvesetflags);
    if (ad->curves == NULL) return;
    curves = PORT_CUT_PTR(ad->curves);
    flags = PORT_CUT_PTR(ad->curveflags);
    total = ad->nnodes * ad->ncurves;
    if (!port_visit_once(curves)) return;
    port_swap32(curves, total);
    if (flags == NULL) return;
    for (k = 0; k < total; k++) {
        struct nuanimcurvedata_s *cd;
        u8 *mask;
        u16 *ixs;
        s32 nkeys = 0;
        if (flags[k] == 0 || curves[k].data.curvedata == NULL) continue;
        cd = PORT_CUT_PTR(curves[k].data.curvedata);
        if (!port_visit_once(cd)) continue;
        port_swap32(cd, 3);
        mask = PORT_CUT_PTR(cd->mask);
        ixs = PORT_CUT_PTR(cd->key_ixs);
        if (ixs != NULL && port_visit_once(ixs)) port_swap16(ixs, ad->nchunks);
        if (mask == NULL || ixs == NULL || cd->key_array == NULL) continue;
        for (c = 0; c < ad->nchunks; c++) {
            s32 n = ixs[c] + port_popcount32(mask + c * 4);
            if (n > nkeys) nkeys = n;
        }
        if (!port_visit_once(PORT_CUT_PTR(cd->key_array))) continue;
        switch (flags[k]) {
        case NUANIMKEYTYPE_BIG: port_swap32(PORT_CUT_PTR(cd->key_array), nkeys * 4); break;
        case NUANIMKEYTYPE_INTEGER: port_swap32(PORT_CUT_PTR(cd->key_array), nkeys * 2); break;
        case NUANIMKEYTYPE_SMALL: port_swap16(PORT_CUT_PTR(cd->key_array), nkeys * 2); break;
        default: break;
        }
    }
}

static void port_swap_cut_locator(struct NUGCUTLOCATOR_s *loc, s32 delta) {
    if (!port_visit_once(loc)) return;
    port_swap32(&loc->mtx, 16);
    port_swap32(&loc->pivot, 3);
    PORT_S32(loc->rate);
    PORT_S32(loc->anim);
    PORT_S32(loc->direction);
    PORT_S32(loc->param1);
    PORT_S32(loc->param2);
    port_swap_cut_animdata2(PORT_CUT_PTR(loc->anim), delta);
}

static void port_swap_cutscene_image(struct NUGCUTSCENE_s *cs) {
    s32 delta, i;
    port_swap32(cs, 10);
    delta = (s32)cs - cs->address_offset;
    port_visit_reset();
    if (cs->bbox != NULL) port_swap32(PORT_CUT_PTR(cs->bbox), 6);
    if (cs->cameras != NULL) {
        struct NUGCUTCAMSYS_s *cam = PORT_CUT_PTR(cs->cameras);
        PORT_S32(cam->ncutcams);
        PORT_S32(cam->cutcams);
        PORT_S32(cam->camanim);
        PORT_S32(cam->camchanges);
        if (cam->cutcams != NULL) {
            struct NUGCUTCAM_s *cc = PORT_CUT_PTR(cam->cutcams);
            for (i = 0; i < (s32)cam->ncutcams; i++) port_swap32(&cc[i].mtx, 16);
        }
        port_swap_cut_animdata2(PORT_CUT_PTR(cam->camanim), delta);
        port_swap_cut_stateanim(PORT_CUT_PTR(cam->camchanges), delta);
    }
    if (cs->locators != NULL) {
        struct NUGCUTLOCATORSYS_s *ls = PORT_CUT_PTR(cs->locators);
        PORT_S32(ls->locators);
        PORT_S32(ls->locator_types);
        if (ls->locators != NULL) {
            struct NUGCUTLOCATOR_s *l = PORT_CUT_PTR(ls->locators);
            for (i = 0; i < ls->nlocators; i++) port_swap_cut_locator(&l[i], delta);
        }
        if (ls->locator_types != NULL) {
            struct NUGCUTLOCATORTYPE_s *t = PORT_CUT_PTR(ls->locator_types);
            for (i = 0; i < ls->ntypes; i++) {
                PORT_S32(t[i].name);
                PORT_S16(t[i].ix);
            }
        }
    }
    if (cs->rigids != NULL) {
        struct NUGCUTRIGIDSYS_s *rs = PORT_CUT_PTR(cs->rigids);
        PORT_S32(rs->rigids);
        PORT_S16(rs->nrigids);
        if (rs->rigids != NULL) {
            struct NUGCUTRIGID_s *r = PORT_CUT_PTR(rs->rigids);
            for (i = 0; i < rs->nrigids; i++) {
                port_swap32(&r[i].mtx, 16);
                PORT_S32(r[i].name);
                PORT_S32(r[i].special.scene);
                PORT_S32(r[i].special.special);
                PORT_S32(r[i].anim);
                PORT_S32(r[i].visibiltyanim);
                PORT_S32(r[i].locators);
                port_swap_cut_animdata2(PORT_CUT_PTR(r[i].anim), delta);
                port_swap_cut_stateanim(PORT_CUT_PTR(r[i].visibiltyanim), delta);
            }
        }
    }
    if (cs->chars != NULL) {
        struct NUGCUTCHARSYS_s *chs = PORT_CUT_PTR(cs->chars);
        PORT_S32(chs->chars);
        PORT_S16(chs->nchars);
        if (chs->chars != NULL) {
            struct NUGCUTCHAR_s *ch = PORT_CUT_PTR(chs->chars);
            for (i = 0; i < chs->nchars; i++) {
                port_swap32(&ch[i].mtx, 16);
                PORT_S32(ch[i].name);
                PORT_S32(ch[i].char_anim);
                PORT_S32(ch[i].joint_anim);
                PORT_S32(ch[i].face_anim);
                PORT_S32(ch[i].character);
                PORT_S32(ch[i].locators);
                PORT_S32(ch[i].animrate);
                port_swap_cut_animdata2(PORT_CUT_PTR(ch[i].char_anim), delta);
                port_swap_cut_animdata2(PORT_CUT_PTR(ch[i].joint_anim), delta);
                port_swap_cut_animdata2(PORT_CUT_PTR(ch[i].face_anim), delta);
            }
        }
    }
    if (cs->triggersys != NULL) {
        struct NUGCUTTRIGGERSYS_s *ts = PORT_CUT_PTR(cs->triggersys);
        PORT_S32(ts->ntriggers);
        PORT_S32(ts->triggers);
        if (ts->triggers != NULL) {
            struct NUGCUTTRIGGER_s *t = PORT_CUT_PTR(ts->triggers);
            for (i = 0; i < ts->ntriggers; i++) {
                PORT_S16(t[i].ix);
                PORT_S16(t[i].pad);
                PORT_S32(t[i].triggername);
                PORT_S32(t[i].enableflag1anim);
                port_swap_cut_stateanim(PORT_CUT_PTR(t[i].enableflag1anim), delta);
            }
        }
    }
}
#undef PORT_S16
#undef PORT_S32
#undef PORT_CUT_PTR
#endif

//PS2
struct NUGCUTSCENE_s * NuGCutSceneLoad(char *fname,union variptr_u *buff,union variptr_u *endbuff)
{
    struct NUGCUTSCENE_s *cutscene;
    s32 fsize;
    
    buff->voidptr = (void*)(((s32)buff->voidptr + 0xf) & 0xfffffff0);
    fsize = NuFileLoadBuffer(fname,buff->voidptr, (s32)endbuff->voidptr - (s32)buff->voidptr);
    if (fsize == 0) {
     NuErrorProlog("..\\nu2.ps2\\gamelib\\gcutscn.c", 0x149)(
         "Could not read from cutscene <fname>, either file is not there or the buffer may be full");
    }
    
    cutscene = (struct NUGCUTSCENE_s *)buff->voidptr;
    buff->voidptr = (void *)((s32)&cutscene->version + fsize);
#ifdef PORT
    if (fsize != 0) port_swap_cutscene_image(cutscene);
#endif
    if (cutscene->version != 1) {
        NuErrorProlog("..\\nu2.ps2\\gamelib\\gcutscn.c", 0x14e)
            ("Out of date version of cutscene <%s>, you have version <%d>", fname, cutscene->version);
    }
    
    cutscene->address_offset = (s32)cutscene - cutscene->address_offset;
    
    ASSIGN_IF_SET(cutscene->name_table, cutscene->name_table + cutscene->address_offset);
    
    if (cutscene->cameras != NULL) {
        NuGCutCamsSysFixPtrs(cutscene, cutscene->address_offset);
    }
    
    if (cutscene->locators != NULL) {
        NuGCutLocatorSysFixPtrs(cutscene, cutscene->address_offset);
    }
    
    if (cutscene->rigids != NULL) {
        NuGCutRigidSysFixPtrs(cutscene, cutscene->address_offset);
    }
    
    if (cutscene->chars != NULL) {
        NuGCutCharSysFixPtrs(cutscene, cutscene->address_offset);
    }
    
    if (cutscene->triggersys != NULL) {
        NuGCutTriggerSysFixPtrs(cutscene, cutscene->address_offset);
    }

    ASSIGN_IF_SET(cutscene->bbox, (struct NUGCUTBBOX_s*)((s32)cutscene->bbox + cutscene->address_offset));
    
    return cutscene;
}


//PS2
void NuGCutSceneFixUp(struct NUGCUTSCENE_s *cutscene,struct nugscn_s *scene,struct NUTRIGGERSYS_s *triggersys)
{
  if (cutscene != NULL) {
    if (cutscene->rigids != NULL) {
      NuGCutRigidSysFixUp(cutscene,scene);
    }
    if (cutscene->chars != NULL) {
      NuGCutCharSysFixUp(cutscene);
    }
    if (cutscene->locators != NULL) {
      NuGCutLocatorSysFixUp(cutscene->locators);
    }
    if ((cutscene->triggersys != NULL) && (triggersys != NULL)
       ) {
      NuGCutTriggerSysFixUp(cutscene,triggersys);
    }
  }
  return;
}


//PS2
struct instNUGCUTSCENE_s *instNuGCutSceneCreate (struct NUGCUTSCENE_s *cutscene, struct nugscn_s *gscene,
                                                struct instNUTRIGGERSYS_s *itriggersys, char *name, union variptr_u *buff)
{
    struct instNUGCUTSCENE_s *icutscene;

    icutscene = 0;
    if (cutscene != NULL)
    {
        icutscene = buff->voidptr = ALIGN_ADDRESS(buff->voidptr, 0x10);
        buff->voidptr = &icutscene[1];
        
        memset(icutscene, 0, sizeof(struct instNUGCUTSCENE_s));
        
        icutscene->next = active_cutscene_instances;
        if (active_cutscene_instances != NULL) {
            active_cutscene_instances->prev = icutscene;
        }
        
        active_cutscene_instances = icutscene;
        icutscene->cutscene = cutscene;
        if (name != NULL) {
#ifdef PORT
            /* names are up to 16 chars: the GameCube's terminator lands in mtx */
            size_t n = strlen(name);
            memcpy(icutscene->name, name, n < 16 ? n + 1 : 16);
            if (n >= 16) ((char *)&icutscene->mtx)[0] = 0;
#else
            sprintf(icutscene->name, name);
#endif
        }
        
        if (cutscene->cameras != NULL) {
            icutscene->icameras = instNuCGutCamSysCreate(cutscene->cameras, buff);
        }
        
        if (cutscene->rigids != NULL) {
            icutscene->irigids = instNuCGutRigidSysCreate(cutscene, gscene, buff);
        }
        
        if (cutscene->chars != NULL) {
            icutscene->ichars = instNuCGutCharSysCreate(cutscene, buff);
        }
        
        if (cutscene->locators != NULL) {
            icutscene->ilocators = NuCGutLocatorSysCreateInst(cutscene->locators, buff);
        }
        
        if ((cutscene->triggersys != NULL) && (itriggersys != NULL)) {
            icutscene->itriggersys = instNuCGutTriggerSysCreate(cutscene, itriggersys, buff);
        }
        
        instNuGCutSceneCalculateCentre(icutscene, 0);
        icutscene->rate = 1.0f;
    }
    
    return icutscene;
}

void instNuGCutSceneDestroy(struct instNUGCUTSCENE_s *icutscene)
{
  if (icutscene->is_playing != 0)
  {
    instNuGCutSceneEnd(icutscene);
  }
  if (icutscene->next != ((void *) 0))
  {
    icutscene->next->prev = icutscene->prev;
  }
  if (!(icutscene->prev == ((void *) 0)))
  {
    icutscene->prev->next = icutscene->next;
  }
  else
  {
    active_cutscene_instances = icutscene->next;
  }
  return;
}

//PS2
#ifndef PORT
static
#endif
void instNuGCutSceneStart(struct instNUGCUTSCENE_s* icutscene)
{
    icutscene->cframe = 1.0f;
    
    icutscene->is_playing = 1;
    icutscene->played_first_frame = 0;
    
    if (icutscene->icameras != NULL) {
        instNuGCutCamSysStart(icutscene->icameras, icutscene->cutscene->cameras);
    }
    
    if (icutscene->irigids != NULL) {
        instNuGCutRigidSysStart(icutscene->irigids, icutscene->cutscene->rigids);
    }
    
    if (icutscene->ilocators != NULL) {
        instNuGCutLocatorSysStart(icutscene->ilocators, icutscene->cutscene->locators);
    }
    
    if (icutscene->itriggersys != NULL) {
        instNuGCutTriggerSysStart(icutscene);
    }
    return;
}

//PS2
static void instNuGCutSceneEnd(struct instNUGCUTSCENE_s *icutscene)
{
    struct NUGCUTSCENE_s* cutscene;
    float nframes;
    
    cutscene = icutscene->cutscene;
    nframes = cutscene->nframes;
    
    icutscene->is_playing = 0;
    icutscene->cframe = nframes + 1.0f;

//PS2 part
   /* if ( cutscene->rigids != NULL) {
        instNuGCutRigidSysEnd(icutscene->cframe , icutscene);
    }
    
    if (icutscene->ichars != NULL) {
        instNuGCutCharSysEnd(icutscene->cframe, icutscene);
    }
    
    if (icutscene->ilocators != NULL) {
        instNuGCutLocatorSysEnd(icutscene->cframe, icutscene->ilocators, cutscene->locators);
    }*/
    
    return;
}


//PS2
void instNuGCutSceneSetEndCallback(struct instNUGCUTSCENE_s *icutscene,void(*fn)(void*))
{
  icutscene->endfn = fn;
  return;
}

//PS2 MATCH //NGC MATCH
static void instNuGCutSceneClipTest(struct instNUGCUTSCENE_s *icutscene) {
    struct NUGCUTSCENE_s *cutscene;

    cutscene = icutscene->cutscene;
    icutscene->is_visible = 1;
    
    if (cutscene->bbox == NULL) {
        return;
    }

    if ((icutscene->checkmaxdist)) {
        if((NuCameraDistSqr(&icutscene->centre) > icutscene->maxdistsqr)) {
            icutscene->is_visible = 0;
            return;
        }
    }
    
    if (!icutscene->checkbboxclip)
    {
        return;
    }
    
    if (icutscene->has_mtx) {
        if (NuCameraClipTestExtents(&cutscene->bbox->min, &cutscene->bbox->max, &icutscene->mtx) == 0) {
            icutscene->is_visible = 0;
        }
    } else if (NuCameraClipTestExtents(&cutscene->bbox->min, &cutscene->bbox->max, &numtx_identity) == 0) {
        icutscene->is_visible = 0;
    }
    
}

//NGC MATCH
static void instNuGCutRigidSysUpdate(struct instNUGCUTSCENE_s* icutscene, float current_frame) {   
    struct NUGCUTRIGID_s *rigid; 
    struct instNUGCUTRIGID_s *irigid;
    s32 i;
    s32 j;
    struct numtx_s mtx;
    struct NUGCUTSCENE_s *cutscene;
    struct NUGCUTRIGIDSYS_s *rigidsys;
    struct instNUGCUTRIGIDSYS_s *irigidsys;
    s8 newvisibilitystate;
    struct NUGCUTLOCATORSYS_s *locatorsys;
    struct instNUGCUTLOCATORSYS_s *ilocatorsys;
    s32 locix;
    // ------------------------------------------
    struct NUGCUTLOCATOR_s *locator;
    struct instNUGCUTLOCATOR_s *iloctemp;

    
    cutscene = icutscene->cutscene;
    irigidsys = icutscene->irigids;
    rigidsys = cutscene->rigids;
    
    for(i = 0; i < rigidsys->nrigids; i++)
    {
        rigid = &rigidsys->rigids[i];
        irigid = &irigidsys->irigids[i];

        if ((rigid->flags & 2)) {
            continue;
        }
        
        if ((rigid->flags & 4) == 0) {
            continue;
        }
        
        if ((rigid->visibiltyanim != NULL) &&
        (StateAnimEvaluate(rigid->visibiltyanim,&irigid->visibleframeix, (u8 *)&newvisibilitystate,current_frame) != 0)) {
            if (newvisibilitystate != 0) {
                ((irigid->special).special)->instance->flags.visible = 1;
            }
            else {
                ((irigid->special).special)->instance->flags.visible = 0;
            }
        }
        
        if ( ((irigid->special).special)->instance->flags.visible != 0)
        {
            NuGCutRigidCalcMtx(rigid, current_frame, &mtx);
            
            if ((icutscene->has_mtx) != 0)
            {
                NuMtxMul(&mtx, &mtx, &icutscene->mtx);
            }
            
            (irigid->special.special)->instance->mtx = mtx;

            if (((((irigid->special).special)->instance->flags.visible) != 0) && (rigid->first_locator != 0xff)) {
                locatorsys = cutscene->locators;
                ilocatorsys = icutscene->ilocators;
                
                for (j = 0; j < rigid->nlocators; j++) {
                    locator = &locatorsys->locators[rigid->first_locator + j];
                    iloctemp = &ilocatorsys->ilocators[rigid->first_locator + j];
                    instNuGCutLocatorUpdate(icutscene, locatorsys,  iloctemp, locator, current_frame, &mtx);
                }
            }
        }
    }
    return;
}

//NGC MATCH // PS2 MATCH
static void instNuGCutCamSysUpdate(struct instNUGCUTSCENE_s *icutscene, float current_frame) {
    struct instNUGCUTCAMSYS_s *icamsys;
    struct NUGCUTCAMSYS_s *camsys;
    struct nuanimtime_s atime;
    struct NUGCUTCAM_s *cutcam;
    struct instNUGCUTCAM_s *icutcam;
    struct NUGCUTCAMTGT_s *cutcamtgt;
    struct numtx_s aim_mtx;
    float lerp_factor;
    float nframes;
    struct Quat q_from;
    struct Quat q_to;
    struct Quat q_result;
    s32 lerp_out;
    struct nuvec_s campos;
    u8 camchange;
    struct nuanimcurve2_s* curves;
    s8* curveflags;
    s32 curvesetflags;

    
    camsys = icutscene->cutscene->cameras;
    icamsys = icutscene->icameras;
    if ((camsys->camchanges != NULL) && (StateAnimEvaluate(camsys->camchanges, &icamsys->next_switch, &camchange, current_frame) != 0)) {
        icamsys->current_camera = camchange;
    }
    
    for(; (icamsys->next_tgt_ix < icamsys->ntgts) && current_frame >= icamsys->tgts[icamsys->next_tgt_ix].frame; icamsys->next_tgt_ix++) {
            cutcamtgt = &icamsys->tgts[icamsys->next_tgt_ix];
            icutcam = &icamsys->icutcams[camsys->remap_table[cutcamtgt->camid]];
            icutcam->flags |= 2;
            icutcam->tgt_ix = icamsys->next_tgt_ix;
    }

    for(; (icamsys->next_tgt_ix) != 0 && current_frame < icamsys->tgts[icamsys->next_tgt_ix - 1].frame;) {
            icamsys->next_tgt_ix--;
            cutcamtgt = &icamsys->tgts[icamsys->next_tgt_ix];
            icutcam = &icamsys->icutcams[camsys->remap_table[cutcamtgt->camid]];
            icutcam->flags |= 2;
            icutcam->tgt_ix = icamsys->next_tgt_ix;
    }
    
    if (icamsys->current_camera < 0) {
        return;
    }
    
    if ((s32)icamsys->current_camera >= (s32)camsys->ncutcams) {
        NuErrorProlog("..\\nu2.ps2\\gamelib\\gcutscn.c", 0x2e3)("instNuGCutCamSysUpdate: internal error");
    }
    
    icutcam = &icamsys->icutcams[icamsys->current_camera];
    cutcam = &camsys->cutcams[icamsys->current_camera];
    if (((cutcam->flags & 1) != 0) && (cutcam->anim_ix < camsys->camanim->nnodes)) {
        NuAnimData2CalcTime(camsys->camanim, current_frame, &atime);
        curves = &camsys->camanim->curves[(s32)camsys->camanim->ncurves * (s32)cutcam->anim_ix];
        curveflags = &camsys->camanim->curveflags[(s32)camsys->camanim->ncurves * (s32)cutcam->anim_ix];
        curvesetflags = camsys->camanim->curvesetflags[cutcam->anim_ix];
        NuAnimCurve2SetApplyToMatrix(curves, curveflags, curvesetflags, &atime, &cutscenecammtx);
    } else {
        cutscenecammtx = cutcam->mtx;
    }
    
    if ((icutscene->has_mtx) != 0) {
        NuMtxMul(&cutscenecammtx, &cutscenecammtx, &icutscene->mtx);
    }
    
    set_cutscenecammtx = 1;
    if ((icutcam->flags & 2) != 0) {
        lerp_out = 0;
        cutcamtgt = icamsys->tgts + icutcam->tgt_ix;
        nframes = NuFabs(cutcamtgt->nframes);
        
        if ((NuFsign(cutcamtgt->nframes) < 0.0f)) {
            lerp_out = 1;
        }

        if ((lerp_out) && ((current_frame >= cutcamtgt->frame + nframes))) {
            icutcam->flags = icutcam->flags & 0xFD;
            return;
        }
        
        campos = *(struct nuvec_s*)&cutscenecammtx._30;
        aim_mtx = cutscenecammtx;
        
        NuMtxLookAtZ(&aim_mtx, cutcamtgt->tgt);
        if (0.01f < nframes) {
            lerp_factor = (current_frame - cutcamtgt->frame) / nframes;
            if (1.0f < lerp_factor) {
                lerp_out = 1;
            }
            else if (lerp_factor < 0.0f) {
                lerp_out = 0;
            }
        }
        else {
            lerp_factor = 1.0f;
        }
        if (lerp_out) {
            lerp_factor = 1.0f - lerp_factor;
        }
        
        NuMtxToQuat((struct Mtx *)&aim_mtx, &q_to);
        NuMtxToQuat((struct Mtx *)&cutscenecammtx, &q_from);
        NuQuatSlerp(lerp_factor, &q_result, &q_from, &q_to);
        NuQuatToMtx(&q_result, (struct Mtx *)&cutscenecammtx);
        *(struct nuvec_s*)&cutscenecammtx._30 = campos;
    }
    return;
}

//PS2 MATCH
#ifndef PORT
static
#endif
void instNuGCutSceneUpdate(struct instNUGCUTSCENE_s *icutscene,s32 paused)
{
    /*
    NUGCUTSCENE_s* cutscene; //
    float dt; //
    void(*endfn)(void*);
    */
    struct NUGCUTSCENE_s *cutscene;
    float dt;
    float dt1;
    float dt2;
    
    cutscene = icutscene->cutscene;
    if (icutscene->is_disabled)
    {
        return;
    }
    
    if (!icutscene->played_first_frame && icutscene->autostart)
    {
        instNuGCutSceneStart(icutscene);
    }
    
    if ((icutscene->is_playing) == 0)
    {
        return;
    }
    instNuGCutSceneClipTest(icutscene);
    
    if ((icutscene->is_visible) == 0)
    {
        return;
    }

    if ((icutscene->played_first_frame) != 0)
    {
        if (paused == 0) {
            dt = icutscene->cframe + icutscene->rate;
            icutscene->cframe = dt;
            if (1.0f > dt) {
                icutscene->cframe = 1.0f;
            } else {
                if (dt >= (cutscene->nframes + 1.0f) - 1.0f) {
                    if (icutscene->endfn != NULL) {
                        void(*old)(void*) = icutscene->endfn;
                        icutscene->endfn = NULL;
                        old(icutscene);
                    }
                    
                    if (icutscene->next_to_play != NULL) {
                        dt1 = icutscene->cframe -((cutscene->nframes + 1.0f) - 1.0f);
                        if (cutscene->nframes < dt1) {
                            dt1 = 0.0f;
                        }
                        
                        instNuGCutSceneEnd(icutscene);
                        instNuGCutSceneStart(icutscene->next_to_play);
                        icutscene->next_to_play->cframe = icutscene->next_to_play->cframe + dt1;
                        
                        icutscene->next_to_play->played_first_frame = 1;
                        instNuGCutSceneClipTest(icutscene->next_to_play);
                        icutscene->next_to_play->been_updated_this_frame = 1;
                        icutscene->next_to_play = NULL;
                        return;
                    }
                    
                    if ((icutscene->looping) != 0) {
                        dt2 = (icutscene->cframe - ((cutscene->nframes + 1.0f) - 1.0f));
                        if (cutscene->nframes < dt2) {
                            dt2 = 0.0f;
                        }
                        instNuGCutSceneStart(icutscene);
                        icutscene->cframe = icutscene->cframe + dt2;
                        icutscene->played_first_frame = 1;
                    } else {
                        instNuGCutSceneEnd(icutscene);
                    }
                }
            }
        }
    }
    else {
        icutscene->played_first_frame = 1;
    }

    if ((do_cameras != 0) && (icutscene->icameras != NULL)) {
        instNuGCutCamSysUpdate(icutscene, icutscene->cframe);
    }
    if (icutscene->itriggersys != NULL) {
        instNuGCutTriggerSysUpdate(icutscene, icutscene->cframe);
    }
    if ((do_rigids != 0) && (icutscene->irigids != NULL)) {
        instNuGCutRigidSysUpdate(icutscene, icutscene->cframe);
    }
    
    return;
}

//PS2
static void NuGCutCamsSysFixPtrs(struct NUGCUTSCENE_s *cutscene, s32 address_offset)
{
    struct NUGCUTCAMSYS_s *camsys;
    
    if (cutscene->cameras != NULL) {
        camsys = (struct NUGCUTCAMSYS_s *)((s32)cutscene->cameras + address_offset);
        cutscene->cameras = camsys;
        ASSIGN_IF_SET(camsys->cutcams, (struct NUGCUTCAM_s *)((s32)camsys->cutcams + address_offset));
        
        if (camsys->camanim != NULL) {
            camsys->camanim = NuAnimData2FixPtrs(camsys->camanim, address_offset);
        }
        camsys->camchanges = StateAnimFixPtrs(camsys->camchanges, address_offset);
    }
    return;
}

//PS2
static void instNuGCutSceneCalculateCentre(struct instNUGCUTSCENE_s *icutscene,struct numtx_s *mtx)
{
  struct NUGCUTSCENE_s *cutscene;
  
  cutscene = icutscene->cutscene;
  if (cutscene->bbox != NULL) {
    (icutscene->centre).x = ((cutscene->bbox->max).x + (cutscene->bbox->min).x) * 0.5f;
    (icutscene->centre).y = ((cutscene->bbox->max).y + (cutscene->bbox->min).y) * 0.5f;
    (icutscene->centre).z = ((cutscene->bbox->max).z + (cutscene->bbox->min).z) * 0.5f;
  }
  else {
    (icutscene->centre).x = 0.0f;
    (icutscene->centre).y = 0.0f;
    (icutscene->centre).z = 0.0f;
  }
  if (mtx != NULL) {
    NuVecMtxTransform(&icutscene->centre,&icutscene->centre,mtx);
  }
  return;
}

//PS2
struct instNUGCUTCAMSYS_s * instNuCGutCamSysCreate(struct NUGCUTCAMSYS_s *cameras,union variptr_u *buff)
{
  struct instNUGCUTCAMSYS_s *icameras;
  
  icameras = NULL;
  if (((cameras != NULL) && (cameras->ncutcams != 0)) && (buff != NULL ))
  {
    icameras = (struct instNUGCUTCAMSYS_s *)(((int)buff->voidptr + 0xf) & 0xfffffff0);
    buff->voidptr = icameras + 1;
    memset(icameras,0,0x10);
    buff->intaddr = ((u32)buff->voidptr + 0xf) & 0xfffffff0;
    icameras->icutcams = (struct instNUGCUTCAM_s *)buff->intaddr;
    buff->voidptr = (void *)((u32)buff->voidptr + cameras->ncutcams * 4);
    memset(icameras->icutcams,0,cameras->ncutcams << 2);
  }
  return icameras;
}

//PS2
void instNuGCutCamSysStart(struct instNUGCUTCAMSYS_s *icamsys,struct NUGCUTCAMSYS_s *camsys)
{
  struct instNUGCUTCAM_s *icutcam;
  u32 i;
  icamsys->next_switch = '\0';
  icamsys->current_camera = camsys->initial_camid;
  icamsys->next_tgt_ix = '\0';
  for (i = 0; i < camsys->ncutcams; i++)
  {
    icutcam = &icamsys->icutcams[i];
    icutcam->flags = icutcam->flags & 0xfd;
    icutcam->tgt_ix = '\0';
  }

  return;
}


//PS2
static void NuGCutLocatorSysFixPtrs(struct NUGCUTSCENE_s *cutscene,s32 address_offset)
{
  struct NUGCUTLOCATOR_s *locator;
  struct NUGCUTLOCATORTYPE_s *loctype;
  struct NUGCUTLOCATORSYS_s *locatorsys;
  s32 i;
  
  if (cutscene->locators != NULL) {
    locatorsys = (char*)cutscene->locators + address_offset;
    cutscene->locators = locatorsys;
      
    ASSIGN_IF_SET(locatorsys->locators, (struct NUGCUTLOCATOR_s *)((s32)locatorsys->locators + address_offset));
    if ((locatorsys->locators != NULL)) {
      for(i = 0; i < (s32)locatorsys->nlocators; i++)
      {
        locator = &locatorsys->locators[i];
        if (locator->anim != NULL) {
          locator->anim =  NuAnimData2FixPtrs(locator->anim,address_offset);
        }
      }
    }
    ASSIGN_IF_SET(locatorsys->locator_types, (struct NUGCUTLOCATOR_s *)((s32)locatorsys->locator_types + address_offset));
    if ((locatorsys->locator_types != NULL)) {
      for(i = 0; i < (s32)locatorsys->ntypes; i++)
      {
        loctype = &locatorsys->locator_types[i];
        loctype->name = &cutscene->name_table[(s32)(loctype->name)] - 1;
      }
    }
  }
  return;
}

//PS2
void NuGCutLocatorCalcMtx
               (struct NUGCUTLOCATOR_s *locator,float current_frame, struct numtx_s *mtx,struct nuanimtime_s *atime)
{
  char curvesetflags;
  struct nuanimcurve2_s *curves;
  char *curveflags;
  //struct numtx_s* in_t0_lo;
  struct NuVec t;
  struct NuVec r;
  struct nuangvec_s rf;
  

  if (locator->anim != NULL) {
    curves = locator->anim->curves;
    curveflags = locator->anim->curveflags;
    curvesetflags = *locator->anim->curvesetflags;
    if ((curvesetflags & 1U) != 0) {
      r.x = NuAnimCurve2CalcVal(curves + 3,atime,(int)curveflags[3]);
      r.y = NuAnimCurve2CalcVal(curves + 4,atime,(int)curveflags[4]);
      r.z = NuAnimCurve2CalcVal(curves + 5,atime,(int)curveflags[5]);
      rf.x = (s32)(r.x * 10430.378f);
      rf.y = (s32)(r.y * 10430.378f);
      rf.z = (s32)(r.z * 10430.378f);
      NuMtxSetRotateXYZ(mtx,&rf);
    }
    else {
      NuMtxSetIdentity(mtx);
    }
      curvesetflags = *curveflags;
    t.x = NuAnimCurve2CalcVal(curves,atime,(int)curvesetflags);
    t.y = NuAnimCurve2CalcVal(curves + 1,atime,(int)curveflags[1]);
    t.z = NuAnimCurve2CalcVal(curves + 2,atime,(int)curveflags[2]);
    NuMtxTranslate(mtx,&t);
    mtx->_02 = -mtx->_02;
    mtx->_12 = -mtx->_12;
    mtx->_20 = -mtx->_20;
    mtx->_21 = -mtx->_21;
    mtx->_23 = -mtx->_23;
    mtx->_32 = -mtx->_32;
    NuMtxTranslate(mtx,(struct NuVec *)&(locator->mtx)._30);
  }
  else {
     //memcpy

      //*mtx = locator->mtx;
      memcpy(mtx, &locator->mtx, sizeof(struct numtx_s));
  }
  return;
}


//NGC MATCH //PS2
s32 NuGCutLocatorIsVisble
              (struct NUGCUTLOCATOR_s *locator,float current_frame,struct nuanimtime_s *atime,float *rate)
{
  s32 is_visible;
  char *curveflags;
  struct nuanimcurve2_s *curves;
  

  if (locator->anim != NULL) {
    curveflags = locator->anim->curveflags;
    curves = locator->anim->curves;
    is_visible = (s32)NuAnimCurve2CalcVal((struct nuanimcurve2_s *)(curves + 7),atime,(s32)curveflags[7]);
    if ((is_visible != 0) && (rate != NULL)) {
      *rate = NuAnimCurve2CalcVal((struct nuanimcurve2_s *)(curves + 6),atime,(s32)curveflags[6]);
    }
  }
  else {
    is_visible = locator->flags & 8;
    if (((locator->flags & 8) != 0) && (rate != NULL)) {
      *rate = locator->rate;
    }
  }
  return is_visible;
}


//PS2
struct instNUGCUTLOCATORSYS_s * NuCGutLocatorSysCreateInst(struct NUGCUTLOCATORSYS_s * locators, union variptr_u *buff)
{
  struct instNUGCUTLOCATORSYS_s *iloc;
  
  iloc = NULL;

  if (((locators != NULL) &&
      (iloc = NULL, locators->nlocators != '\0')) &&
     (buff != NULL)) {
    iloc = (struct instNUGCUTLOCATORSYS_s *)(((s32)buff->voidptr + 0xf) & 0xfffffff0);
    buff->voidptr = iloc + 1;
    iloc->ilocators = NULL;
    buff->intaddr = (u32)(((u32)buff->voidptr + 0xf) & 0xfffffff0);
    iloc->ilocators = (struct instNUGCUTLOCATOR_s *) buff->intaddr;
    buff->voidptr = (void *)((u32)buff->voidptr + (u32)locators->nlocators * 8);
    memset(iloc->ilocators,0,((u32)locators->nlocators << 3));
  }
  return iloc;
}

//PS2 MATCH
void instNuGCutLocatorUpdate
               (struct instNUGCUTSCENE_s *icutscene,struct NUGCUTLOCATORSYS_s *locatorsys,
               struct instNUGCUTLOCATOR_s *ilocator,struct NUGCUTLOCATOR_s *locator,
                float current_frame,struct numtx_s * wm)
{
    struct NUGCUTLOCATORTYPE_s* loctype;
    
    loctype = &locatorsys->locator_types[locator->locator_type];
    
    if ((loctype->flags & 1U) != 0) {
        instNuGCutDebrisLocatorUpdate(locatorsys, ilocator, locator, current_frame, wm);
    }
    else if (((loctype->flags & 2U) != 0) && (loctype->ix != 0xffff)) {
        (locatorfns[loctype->ix].fn)(icutscene, locatorsys, ilocator, locator, current_frame, wm);
    }
    
    return;
}

//PS2
static void instNuGCutLocatorSysUpdate(struct instNUGCUTSCENE_s *icutscene,float current_frame)
{
  struct NUGCUTLOCATORSYS_s *locatorsys;
  struct instNUGCUTLOCATORSYS_s *ilocatorsys;
  struct NUGCUTLOCATOR_s *locator;
  //struct NUGCUTSCENE_s* cutscene;
  u32 i;
    
  locatorsys = icutscene->cutscene->locators;    //locatorsys = cutscene->locators;
  ilocatorsys = icutscene->ilocators;
    for (i = 0; i < locatorsys->nlocators; i++)
    {
      locator = &locatorsys->locators[i];
      if ((locator->flags & 1) == 0) {
        if ((locator->flags & 2) == 0) {
            if (icutscene->has_mtx) {
            instNuGCutLocatorUpdate
                      (icutscene,locatorsys,ilocatorsys->ilocators + i,locator,current_frame,
                       &icutscene->mtx);
          }
          else {
            instNuGCutLocatorUpdate
                      (icutscene,locatorsys,ilocatorsys->ilocators + i,locator,current_frame,0);
          }
        }
      }
    }
  return;
}

//PS2
void instNuGCutLocatorSysStart(struct instNUGCUTLOCATORSYS_s *ilocatorsys,struct NUGCUTLOCATORSYS_s *locatorsys )
{
  struct instNUGCUTLOCATOR_s *ilocator;
  u32 i;
  for (i = 0; i < ((u32) locatorsys->nlocators); i++)
  {
    ilocator = &ilocatorsys->ilocators[i];
    ilocator->timer = 0.0f;
  }

  return;
}

//PS2
static s32 LookupLocatorFn(char* name)
{
    s32 ix = 0;
      if (locatorfns != NULL) {
          while (locatorfns[ix].name) {
              if (strcasecmp(name,locatorfns[ix].name) == 0) {
                  return ix;
              }
              ix++;
          }
      }
  return -1;
}

//PS2
#ifndef PORT
static
#endif
void NuGCutLocatorSysFixUp(struct NUGCUTLOCATORSYS_s *locatorsys)
{
  u32 i;
  struct NUGCUTLOCATORTYPE_s *loctype;

    for(i = 0; i < locatorsys->ntypes; i++) {
          
      loctype = &locatorsys->locator_types[i];
      if ((loctype->flags & 1) != 0) {
        loctype->ix = LookupDebrisEffect(loctype->name);
      }
      else if ((loctype->flags & 2) != 0) {
        loctype->ix = LookupLocatorFn(loctype->name);
      }
      
    }
  return;
}

//NGC-PS2 MATCH
void CalculateLocatorDirection(enum locdir ldir, struct numtx_s* mtx, struct nuvec_s* dir) {
    s32 calc_rots;

    calc_rots = 0;
    switch (ldir) {
    case LOCATOR_NO_DIRECTION:
    case LOCATOR_UP:
        dir->x = dir->z = 0.0f;
        dir->y = 1.0f;
        break;
    case LOCATOR_DOWN:
        dir->x = dir->z = 0.0f;
        dir->y = -1.0f;
        break;
    case LOCATOR_X:
        dir->x = 1.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        calc_rots = 1;
        break;
    case LOCATOR_NEGX:
        dir->x = -1.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        calc_rots = 1;
        break;
    case LOCATOR_Y:
        dir->x = 0.0f;
        dir->y = 1.0f;
        dir->z = 0.0f;
        calc_rots = 1;
        break;
    case LOCATOR_NEGY:
        dir->x = 0.0f;
        dir->y = -1.0f;
        dir->z = 0.0f;
        calc_rots = 1;
        break;
    case LOCATOR_Z:
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 1.0f;
        calc_rots = 1;
        break;
    case LOCATOR_NEGZ:
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = -1.0f;
        calc_rots = 1;
        break;
    }
    if (calc_rots != 0) {
        NuVecMtxRotate(dir, dir, mtx);
    }
}

//NGC MATCH
#ifndef PORT
static
#endif
void instNuGCutDebrisLocatorUpdate(struct NUGCUTLOCATORSYS_s* locatorsys, struct instNUGCUTLOCATOR_s* ilocator, struct NUGCUTLOCATOR_s* locator, float current_frame, struct numtx_s* wm) {

    struct numtx_s mtx;
    float rate;
    s32 num_shots;
    struct NUGCUTLOCATORTYPE_s* loctypes;
    u8 debtype;
    s16 roty;
    s16 rotz;
    struct nuanimtime_s atime;
    struct nuvec_s dir;
    s32 key_; //temp?
    
    loctypes = locatorsys->locator_types;
    debtype = loctypes[locator->locator_type].ix;
    if (debtype != 0xff) { //0x7 ?? --> ix
        if (locator->anim != NULL) {
            NuAnimData2CalcTime(locator->anim,current_frame,&atime);
        }
        if (NuGCutLocatorIsVisble(locator,current_frame,&atime,&rate) != 0) {
            if (rate > 0.0f) {
                if (rate < 0.0f) {
                    rate = 0.0f;
                }
                num_shots = 0;
                for (ilocator->timer += rate; 0.0f < ilocator->timer; ilocator->timer -= 1.0f) {
                        num_shots++;
                }
                if (num_shots != 0) {
                    NuGCutLocatorCalcMtx(locator,current_frame,&mtx,&atime);
                    if ((locator->flags & 4) != 0) {
                        NuMtxPreTranslate(&mtx,&locator->pivot);
                    }
                    if (wm != NULL) {
                        NuMtxMul(&mtx,&mtx,wm);
                    }
                    CalculateLocatorDirection(locator->direction,&mtx,&dir);
                    roty = NuAngSub((NuAtan2(dir.x,dir.z) * 10430.378f),0x4000);
                    rotz = (s16)(NuAtan2(NuFsqrt(dir.x * dir.x + dir.z * dir.z),-dir.y) * 10430.378f);
                    if ((locator->flags & 0x10) != 0) {
                        key_ = -1;
                        AddFiniteShotDebrisEffect(&key_,debtype,(struct nuvec_s *)&mtx._30,num_shots);
                        DebrisEmitterOrientation(key_,rotz,roty);
                    }
                    else {
                        if ((((debtype == 0x23) || (debtype == 10)) || (debtype == 0x24)) ||
                           (((debtype == 9 || (debtype == 0x19)) || (debtype == 0x25)))) {
                            num_shots = num_shots / 2;
                        }
                        AddVariableShotDebrisEffect(debtype,(struct nuvec_s *)&mtx._30,num_shots,rotz,roty );
                    }
                }
            }
            else {
                ilocator->timer = 0.0f;
            }
        }
    }
    return;
}

//PS2
static void NuGCutRigidSysFixPtrs(struct NUGCUTSCENE_s* cutscene, s32 address_offset)
{

    struct NUGCUTRIGIDSYS_s *rigidsys;
    struct NUGCUTRIGID_s *rigid;
    s32 i;

  
    if (cutscene->rigids != NULL) {
        rigidsys = (struct NUGCUTRIGIDSYS_s *)((int)cutscene->rigids + address_offset);
        cutscene->rigids = rigidsys;
        ASSIGN_IF_SET(rigidsys->rigids, (struct NUGCUTRIGID_s *)((int)(rigidsys->rigids) + address_offset)); //rigidsys[address_offset].rigids
        
        if ((rigidsys->rigids != NULL)) {
            for(i = 0; i < rigidsys->nrigids; i++)
            {
                rigid = &rigidsys->rigids[i];
                if (rigid->name != NULL) {
                    rigid->name = &cutscene->name_table[(u32)rigid->name] - 1; // ????
                }

                if (rigid->anim != NULL) {
                    rigid->anim = NuAnimData2FixPtrs(rigid->anim, address_offset);
                }
                rigid->visibiltyanim = StateAnimFixPtrs(rigid->visibiltyanim, address_offset);
            }
        }
    }
    return;
}

//PS2
#ifndef PORT
static
#endif
void NuGCutRigidSysFixUp(struct NUGCUTSCENE_s *cutscene,struct nugscn_s *scene)
{
    struct NUGCUTRIGIDSYS_s *rigidsys;
    struct NUGCUTLOCATORSYS_s *locator;
    struct NUGCUTRIGID_s *rigid;
    s32 i;
    
    
    rigidsys = cutscene->rigids;
    locator = cutscene->locators;
    if (scene != NULL) {
        for(i = 0; i < rigidsys->nrigids; i++)
        {
            rigid = &rigidsys->rigids[i];
            
            if (NuSpecialFind(scene, &rigid->special, rigid->name) != 0) {
                rigid->flags |= 4;
            }
            
            if (rigid->nlocators == 0) {
                rigid->first_locator = 0xff;
            }
            else if ((s32)rigid->locators < 0xff) {
                rigid->first_locator = rigid->locators;
                rigid->locators = &locator->locators[(s32)rigid->locators];
            }
            else {
                rigid->first_locator = 0xff;
            }
        }
    }
    return;
}

//PS2
static struct instNUGCUTRIGIDSYS_s *
instNuCGutRigidSysCreate(struct NUGCUTSCENE_s *cutscene,struct nugscn_s *gscene,union variptr_u *buff)
{
    
    struct NUGCUTRIGIDSYS_s *rigids;
    struct instNUGCUTRIGIDSYS_s *irigids;
    struct NUGCUTRIGID_s *cutrigid;
    struct instNUGCUTRIGID_s *icutrigid;
    s32 i;
    s32 iVar4;
    s32 iVar5;
    
    irigids = NULL;
    rigids = cutscene->rigids;
    if ((rigids != NULL) && (rigids->nrigids != 0) && (buff != NULL))
    {
        irigids = buff->voidptr = (struct instNUGCUTRIGIDSYS_s *)ALIGN_ADDRESS(buff->voidptr, 0x10);
        buff->voidptr = &irigids[1];
        
        irigids->irigids = NULL;
        icutrigid = buff->voidptr = (struct instNUGCUTRIGID_s *)ALIGN_ADDRESS(buff->voidptr, 0x10);
        irigids->irigids = icutrigid;
        
        buff->voidptr = &buff->voidptr[rigids->nrigids * sizeof(struct instNUGCUTRIGID_s)];
        memset(irigids->irigids, 0, (rigids->nrigids * sizeof(struct instNUGCUTRIGID_s)));
        
        for (i = 0; i < rigids->nrigids; i++)
        {
            cutrigid = &rigids->rigids[i];
            icutrigid = &irigids->irigids[i];
            if ((gscene != NULL) && (gscene != cutrigid->special.scene)) {
                if (cutrigid->special.special != NULL) {
                    icutrigid->special.scene = gscene;
                    iVar4 = (s32)cutrigid->special.scene->specials;
                    iVar5 = (s32)cutrigid->special.special;
                    icutrigid->special.special = &gscene->specials[FAST_DIV_20(iVar5 - iVar4)];
                }
            }
            else {
                icutrigid->special = cutrigid->special;
            }
        }
    }
    return irigids;
}



//PS2 Match
#ifndef PORT
static
#endif
void NuGCutRigidCalcMtx(struct NUGCUTRIGID_s* rigid, float current_frame, struct numtx_s* mtx)
{
  struct nuanimcurve2_s *curves;
  struct nuanimtime_s atime;
  struct NuVec t;
  struct NuVec r;
  struct nuangvec_s rf;
  struct NuVec scale;
  char *curveflags;
  char curvesetflags;
  
  if (rigid->anim != NULL) {
    curves = rigid->anim->curves;
    curvesetflags = *rigid->anim->curvesetflags;
    curveflags = rigid->anim->curveflags;
    NuAnimData2CalcTime(rigid->anim,current_frame,&atime);
    if ((curvesetflags & 1) != 0) {
      r.x = NuAnimCurve2CalcVal(curves + 3,&atime,(s32)curveflags[3]);
      r.y = NuAnimCurve2CalcVal(curves + 4,&atime,(s32)curveflags[4]);
      r.z = NuAnimCurve2CalcVal(curves + 5,&atime,(s32)curveflags[5]);
      rf.x = (s32)(r.x * 10430.378f);
      rf.y = (s32)(r.y * 10430.378f);
      rf.z = (s32)(r.z * 10430.378f);
      NuMtxSetRotateXYZ(mtx,&rf);
    }
    else {
      NuMtxSetIdentity(mtx);
    }
    if ((curvesetflags & 8) != 0) {
      scale.x = NuAnimCurve2CalcVal(curves + 6,&atime,(s32)curveflags[6]);
      scale.y = NuAnimCurve2CalcVal(curves + 7,&atime,(s32)curveflags[7]);
      scale.z = NuAnimCurve2CalcVal(curves + 8,&atime,(s32)curveflags[8]);
      NuMtxPreScale(mtx,&scale);
    }
    t.x = NuAnimCurve2CalcVal(curves,&atime,(s32)*curveflags);
    t.y = NuAnimCurve2CalcVal(curves + 1,&atime,(s32)curveflags[1]);
    t.z = NuAnimCurve2CalcVal(curves + 2,&atime,(s32)curveflags[2]);
    NuMtxTranslate(mtx,&t);
    mtx->_02 = -mtx->_02;
    mtx->_12 = -mtx->_12;
    mtx->_20 = -mtx->_20;
    mtx->_21 = -mtx->_21;
    mtx->_23 = -mtx->_23;
    mtx->_32 = -mtx->_32;
    NuMtxTranslate(mtx,(struct NuVec*)&(rigid->mtx)._30);	//CHECK param2!
  }
  else {
    //memcpy
      *mtx = rigid->mtx;
  }
  return;
}

//PS2
#ifndef PORT
static
#endif
void instNuGCutRigidSysStart(struct instNUGCUTRIGIDSYS_s *irigidsys,struct NUGCUTRIGIDSYS_s *rigidsys)
{
  u32 i;
    
  for(i = 0; i < rigidsys->nrigids; i++) {
      irigidsys->irigids[i].visibleframeix = '\0';
  }
}

//NGC MATCH
static void instNuGCutRigidSysRender(struct instNUGCUTSCENE_s *icutscene,float current_frame) {

    s32 i;
    s32 j;
    struct numtx_s mtx;
    struct instNUGCUTRIGIDSYS_s *irigidsys;
    struct NUGCUTSCENE_s *cutscene;
    struct NUGCUTRIGIDSYS_s *rigidsys;
    char newvisibilitystate;
    struct NUGCUTLOCATORSYS_s *locatorsys;
    struct instNUGCUTLOCATORSYS_s *ilocatorsys;
    s32 locix;
    // --------------------------------------
    struct NUGCUTRIGID_s *rigidtemp;
    struct NUGCUTLOCATOR_s *loctemp1;
    struct instNUGCUTLOCATOR_s *iloctemp2;
    struct instNUGCUTRIGID_s *irigidtemp;
    
    irigidsys = icutscene->irigids;
    cutscene = icutscene->cutscene;
    rigidsys = cutscene->rigids;
    
    for(i = 0; i < rigidsys->nrigids; i++) {
        rigidtemp = &rigidsys->rigids[i];
        irigidtemp = &irigidsys->irigids[i];

        if ((rigidtemp->flags & 2) == 0) {
            continue;
        }
        
        if ((rigidtemp->flags & 4) == 0) {
            continue;
        }
        
        if ((rigidtemp->visibiltyanim != NULL) &&
            (StateAnimEvaluate(rigidtemp->visibiltyanim, &irigidtemp->visibleframeix, &newvisibilitystate, current_frame) != 0)) {
                if (newvisibilitystate != 0) {
                    ((irigidtemp->special).special)->instance->flags.visible = 1;
                }
                else {
                    ((irigidtemp->special).special)->instance->flags.visible = 0;
                }
            }
        
        if ((((irigidtemp->special).special)->instance->flags.visible)) {
            NuGCutRigidCalcMtx(rigidtemp, current_frame, &mtx);
            
            if (icutscene->has_mtx != 0) {
                NuMtxMul(&mtx, &mtx, &icutscene->mtx);
            }
            
            if (NuCutSceneRigidCollisionCheck != NULL) {
                (*NuCutSceneRigidCollisionCheck)(rigidtemp, &mtx);
            }
            
            if (rigidtemp->first_locator != 0xff) {
                locatorsys = cutscene->locators;
                ilocatorsys = icutscene->ilocators;
                
                for (j = 0; j < rigidtemp->nlocators; j++) {
                    iloctemp2 = &ilocatorsys->ilocators[rigidtemp->first_locator + j];
                    loctemp1 = &locatorsys->locators[rigidtemp->first_locator + j];
                    instNuGCutLocatorUpdate(icutscene, locatorsys,  iloctemp2, loctemp1, current_frame, &mtx);
                }
            }
        }
    }
    return;
}

//PS2 (change bifields from s32 to s16 type)
static void instNuGCutSceneRender(struct instNUGCUTSCENE_s *icutscene)
{
    
    if (icutscene->is_disabled) {
        return;
    }
    
    if (!icutscene->is_playing) {
        return;
    }
    
    if (!icutscene->is_visible){
        return;
    }
    
    if ((do_rigids != 0) && (icutscene->irigids != NULL)) {
        instNuGCutRigidSysRender(icutscene, icutscene->cframe);
    }
    if ((do_chars != 0) && (icutscene->ichars != NULL)) {
        instNuGCutCharSysRender(icutscene, icutscene->cframe);
    }
    if ((do_locator != 0) && (icutscene->ilocators != NULL)) {
        instNuGCutLocatorSysUpdate(icutscene, icutscene->cframe);
    }
}


//PS2
static void NuGCutCharSysFixPtrs(struct NUGCUTSCENE_s* cutscene, s32 address_offset)
{
    struct NUGCUTCHAR_s *cutchar;
    struct NUGCUTCHARSYS_s *charsys;
    s32 i;
    
    if (cutscene->chars != NULL) {
        charsys = (struct NUGCUTCHARSYS_s *)((s32) cutscene->chars + address_offset);
        cutscene->chars = charsys;

        ASSIGN_IF_SET(charsys->chars, (struct NUGCUTCHAR_s* )((s32)charsys->chars + address_offset));
        
        if (charsys->chars != NULL)
        {
            for(i = 0; i < charsys->nchars; i++) {
                cutchar = &charsys->chars[i];
                if (cutchar->name != NULL) {
                    cutchar->name = &cutscene->name_table[(s32)cutchar->name] - 1;
                }
                
                if (cutchar->char_anim != NULL) {
                    cutchar->char_anim = NuAnimData2FixPtrs(cutchar->char_anim, address_offset);
                }
                
                if (cutchar->joint_anim != NULL) {
                    cutchar->joint_anim = NuAnimData2FixPtrs(cutchar->joint_anim, address_offset);
                }
                
                if (cutchar->face_anim != NULL) {
                    cutchar->face_anim = NuAnimData2FixPtrs(cutchar->face_anim, address_offset);
                }
            }
        }
    }
    return;
}

static void NuGCutCharSysFixUp(struct NUGCUTSCENE_s* cutscene) 
{
  if (NuCutSceneFindCharacters != NULL) {
    (*NuCutSceneFindCharacters)(cutscene);
  }
  return;
}


//PS2
static struct instNUGCUTCHARSYS_s * instNuCGutCharSysCreate(struct NUGCUTSCENE_s *cutscene,union variptr_u *buff)
{
    
    struct NUGCUTCHARSYS_s *chars;
    struct instNUGCUTCHARSYS_s *ichars;
    struct NUGCUTCHAR_s *cutchar;
    struct instNUGCUTCHAR_s *icutchar;
    s32 i;
    
    ichars = NULL;
    chars = cutscene->chars;
    if (((chars != NULL) && (chars->nchars != 0)) && (buff != NULL))
    {
        ichars = buff->voidptr = ALIGN_ADDRESS(buff->voidptr, 0x10);
        buff->voidptr = &ichars[1];
        
        ichars->ichars = NULL;
        
        icutchar = buff->voidptr = ALIGN_ADDRESS(buff->voidptr, 0x10);
        ichars->ichars = icutchar;
        
        buff->voidptr = buff->voidptr + (chars->nchars * sizeof(struct instNUGCUTCHAR_s));
        memset(ichars->ichars, 0, chars->nchars * sizeof(struct instNUGCUTCHAR_s));
        
        for (i = 0; i < chars->nchars; i++)
        {
            cutchar = &chars->chars[i];
            icutchar = &ichars->ichars[i];
            icutchar->current_animix = -1;
            icutchar->prev_animix = -1;
            if (cutchar->flags & 2)
            {
                if (NuCutSceneCharacterCreateData != NULL)
                {
                    (*NuCutSceneCharacterCreateData)(cutchar, icutchar, buff);
                }
            }
            else {
                icutchar->character = cutchar->character;
            }
        }
    }
    
    return ichars;
}

//PS2
void instNuGCutCharSysRender(struct instNUGCUTSCENE_s *icutscene,float current_frame)
{
  struct NUGCUTSCENE_s *cutscene;
  struct instNUGCUTCHARSYS_s *icharsys;
  struct NUGCUTCHARSYS_s *charsys;
  struct instNUGCUTCHAR_s *icutchar;
  struct NUGCUTCHAR_s* cutchar;
  s32 i;
  
  cutscene = icutscene->cutscene;
  icharsys = icutscene->ichars;
  charsys = cutscene->chars;
  if ((NuCutSceneCharacterRender != NULL))
  {
    for(i = 0; i < (s32)charsys->nchars; i++)
    {
      cutchar = &charsys->chars[i];
      icutchar = &icharsys->ichars[i];
      if (icutchar->character != NULL) {
        (*NuCutSceneCharacterRender)
                  (icutscene,cutscene,icutchar,cutchar, current_frame);
      }
    }
  }
  return;
}


//PS2
void NuGCutCharAnimProcess
               (struct NUGCUTCHAR_s *cutchar,float current_frame,struct numtx_s *mtx,s32 *is_visible,
                u32 *animix,float *animrate,float *blendframes)
{
    
    struct nuanimtime_s atime;
    struct NuVec t;
    struct NuVec r;
    struct nuangvec_s rf;
    float fanimix;
    struct nuanimcurve2_s *curves;
    char *curveflags;
    s32 curvesetflags;

    if (cutchar->char_anim != NULL) {
        NuAnimData2CalcTime(cutchar->char_anim, current_frame, &atime);
        curves = cutchar->char_anim->curves;
        curveflags = cutchar->char_anim->curveflags;
        curvesetflags = *cutchar->char_anim->curvesetflags;
        if (cutchar->char_anim->ncurves >= 7) {
            *is_visible = NuAnimCurve2CalcVal(&curves[6], &atime, (int)curveflags[6]);
        }
        else {
            *is_visible = cutchar->flags & 1;
        }
        
        if (animix != 0) {
            if (cutchar->char_anim->ncurves >= 8) {
                fanimix = NuAnimCurve2CalcVal(&curves[7], &atime, (int)curveflags[7]);
                if (fanimix < 0.0f) {
                    *animix = 0xFF;
                } else {
                    *animix = fanimix;
                }
            }
            else {
                *animix = cutchar->animix;
            }
        }
        
        if (*is_visible == 0) {
            return;
        }
        
        if (curvesetflags & 1) {
            r.x = NuAnimCurve2CalcVal(&curves[3], &atime, (int)curveflags[3]);
            r.y = NuAnimCurve2CalcVal(&curves[4], &atime, (int)curveflags[4]);
            r.z = NuAnimCurve2CalcVal(&curves[5], &atime, (int)curveflags[5]);
            rf.x = (s32)(r.x * DEG_TO_FIXED_POINT);
            rf.y = (s32)(r.y * DEG_TO_FIXED_POINT);
            rf.z = (s32)(r.z * DEG_TO_FIXED_POINT);
            NuMtxSetRotateXYZ(mtx, &rf);
        }
        else {
            NuMtxSetIdentity(mtx);
        }
        
        t.x = NuAnimCurve2CalcVal(&curves[0], &atime, (s32)curveflags[0]);
        t.y = NuAnimCurve2CalcVal(&curves[1], &atime, (s32)curveflags[1]);
        t.z = NuAnimCurve2CalcVal(&curves[2], &atime, (s32)curveflags[2]);
        NuMtxTranslate(mtx, &t);
        mtx->_02 = -mtx->_02;
        mtx->_12 = -mtx->_12;
        mtx->_20 = -mtx->_20;
        mtx->_21 = -mtx->_21;
        mtx->_23 = -mtx->_23;
        mtx->_32 = -mtx->_32;
        
        if (animrate != 0) {
            if (cutchar->char_anim->ncurves >= 10)
            {
                *animrate = NuAnimCurve2CalcVal(&curves[9], &atime, (s32)curveflags[9]);
            }
            else {
                *animrate = cutchar->animrate;
            }
        }
        
        if (blendframes == NULL) {
            return;
        }
        
        if (8 < cutchar->char_anim->ncurves) {
            *blendframes = NuAnimCurve2CalcVal(&curves[8], &atime, (s32)curveflags[8]);
            return;
        }
    } 
    else {
        *is_visible = (s32)cutchar->flags & 1;
        if (animix != 0) {
            *animix = cutchar->animix;
        }
        if (is_visible == NULL) {
            return;
        }
        
        *mtx = cutchar->mtx;  
        
        if (animrate != 0) {
            *animrate = cutchar->animrate;
        }
        if (blendframes == NULL) {
            return;
        }
    }
    
    *blendframes = cutchar->blendframes;
    return;
}

//PS2
static void NuGCutTriggerSysFixPtrs(struct NUGCUTSCENE_s *cutscene,s32 address_offset)
{
    struct NUGCUTTRIGGERSYS_s *triggersys;
    struct NUGCUTTRIGGER_s *trigger;
    s32 i;
    
    if (cutscene->triggersys != NULL) {
        triggersys = (struct NUGCUTTRIGGERSYS_s *)((int)cutscene->triggersys + address_offset);
        cutscene->triggersys = triggersys;
        
        ASSIGN_IF_SET(triggersys->triggers, (struct NUGCUTTRIGGER_s *)((s32)triggersys->triggers + address_offset));
        
        if ((triggersys->triggers != NULL))
        {
            for(i = 0; i < triggersys->ntriggers; i++)  {
                trigger = &triggersys->triggers[i];
                
                ASSIGN_IF_SET(trigger->triggername, (s8 *)trigger->triggername + address_offset);
                
                trigger->enableflag1anim = StateAnimFixPtrs(trigger->enableflag1anim, address_offset);
            }
        }
    }
    return;
}

//PS2
static void NuGCutTriggerSysFixUp(struct NUGCUTSCENE_s *cutscene,struct NUTRIGGERSYS_s *triggersys)
{
  s32 i;
  struct NUGCUTTRIGGERSYS_s *cuttriggersys;
  struct NUGCUTTRIGGER_s *cuttrigger;
  s32 j;
  
  cuttriggersys = cutscene->triggersys;
    for (i = 0; i < cuttriggersys->ntriggers; i++){
          cuttrigger = &cuttriggersys->triggers[i];
          for (j = 0; j < triggersys->ntriggers; j++) {
            cuttrigger->ix = -1;
            if (strcasecmp(cuttrigger->triggername, triggersys->triggers[j].triggername) == 0)
            {
              cuttrigger->ix = (short)j;
              break;
            }
          }
          if (cuttrigger->ix == -1) {
            NuErrorProlog("..\\nu2.ps2\\gamelib\\gcutscn.c",0x8a5)
                ("NuGCutTriggerSysFixUp: Unable to find trigger <%s>",cuttrigger->triggername);
          }
    }
    return;
}

//PS2
struct instNUGCUTTRIGGERSYS_s *instNuCGutTriggerSysCreate(struct NUGCUTSCENE_s *cutscene,
struct instNUTRIGGERSYS_s *itriggersys,union variptr_u *buff)
{
  s32 ncuttrigs;
  struct instNUGCUTTRIGGERSYS_s *icuttrigsys;
  
  icuttrigsys = (struct instNUGCUTTRIGGERSYS_s *)(((s32)buff->voidptr + 0xf) & 0xfffffff0);
  ncuttrigs = cutscene->triggersys->ntriggers;
  buff->voidptr = icuttrigsys + 1;
  memset(icuttrigsys,0,8);
  icuttrigsys->itriggersys = itriggersys;
  icuttrigsys->itriggers = (struct instNUGCUTTRIGGER_s *)buff->voidptr;
  buff->voidptr = (void *)((s32)buff->voidptr + ncuttrigs * 4);
  memset(icuttrigsys->itriggers,0,ncuttrigs * 4);
  return icuttrigsys;
}

//PS2
void instNuGCutTriggerSysUpdate(struct instNUGCUTSCENE_s *icutscene,float current_frame)
{
    s32 i;
    struct instNUGCUTTRIGGERSYS_s *icuttrigsys;
    struct NUGCUTTRIGGERSYS_s *cuttrigsys;
    struct NUGCUTTRIGGER_s *cuttrig;
    struct instNUGCUTTRIGGER_s* icuttrig;
    u8 value;
    
    cuttrigsys = icutscene->cutscene->triggersys;
    icuttrigsys = icutscene->itriggersys;
    for (i = 0; i < cuttrigsys->ntriggers; i++)
    {
        icuttrig = icuttrigsys->itriggers;
        cuttrig = &cuttrigsys->triggers[i];
        if (cuttrig->enableflag1anim != NULL) {
            if (StateAnimEvaluate(cuttrig->enableflag1anim, (u8 *)(&icuttrigsys->itriggers[i]), &value, current_frame) != 0) {
                if (value != '\0') {
                    icuttrigsys->itriggersys->itriggers[cuttrig->ix].enableflags = icuttrigsys->itriggersys->itriggers[cuttrig->ix].enableflags | 1;
                }
                else {
                    icuttrigsys->itriggersys->itriggers[cuttrig->ix].enableflags = icuttrigsys->itriggersys->itriggers[cuttrig->ix].enableflags & 0xfe;
                }
            }
        }
    }
    return;
}


//PS2
static void instNuGCutTriggerSysStart(struct instNUGCUTSCENE_s *icutscene)
{
  struct instNUGCUTTRIGGERSYS_s *icuttrigsys;
  struct NUGCUTTRIGGERSYS_s *cuttrigsys;
  struct instNUGCUTTRIGGER_s *icuttrig;
  s32 i;
  
  icuttrigsys = icutscene->itriggersys;
  cuttrigsys = icutscene->cutscene->triggersys;
    for (i = 0; i < cuttrigsys->ntriggers; i++) //while( i < cuttrigsys->ntriggers)
    {
      icuttrig = &icuttrigsys->itriggers[i];
      icuttrig->next_ix = '\0';
    }
  return;
}

//PS2
#ifndef PORT
static
#endif
int StateAnimEvaluate(struct NUSTATEANIM_s* stateanim, u8* lastix, u8* newstate, float frame)
{
    s32 statechanged;
    u8 ix;
    
    statechanged = 0;
    if (*lastix < stateanim->nchanges) {
        do 
        {
            if (stateanim->frames[*lastix] <= frame) {
                *newstate = stateanim->states[*lastix];
                statechanged = 1;
                *lastix += 1;
            } else {
                break;
            }
        } while (*lastix < stateanim->nchanges);
    }
    
    if (statechanged == 0 && *lastix > 0) {
        do
        {
            if (stateanim->frames[*lastix-1] > frame) {
                *lastix -= 1;
                *newstate = stateanim->states[*lastix];
                statechanged = 1;
            } else {
                break;
            }
        } while (*lastix > 0);
    }
    return statechanged;
}

//PS2
static struct NUSTATEANIM_s * StateAnimFixPtrs(struct NUSTATEANIM_s *sanim, s32 address_offset)
{
    struct NUSTATEANIM_s *rv;

    GET_IF_B_SET(rv, sanim, (s32)&sanim->nchanges + address_offset);
    
    if (rv != NULL) {
        ASSIGN_IF_SET(rv->frames, (s32)rv->frames + address_offset);
        ASSIGN_IF_SET(rv->states, (s32)rv->states + address_offset);
    }
    
    return rv;
}

void NuSetCutSceneCharacterRenderFn(NuCutScnCharacterRndr fn)
{
    NuCutSceneCharacterRender = fn;
    return;
}

void NuSetCutSceneFindCharactersFn(NuCutScnFindCharacters fn)
{
  NuCutSceneFindCharacters = fn;
  return;
}
