#include "system/skinning.h"

struct _GS_VERTEXTL* TVertices; //xform.c
struct _GS_VERTEXPSTL* TVertices2;//pointspr.c

void GS_SetVertexSource(float *vertexptr) {
    GS_SkinVertexSource = (struct _GS_VERTEXSKIN *)vertexptr;
    return;
}

void GS_SetBlendSource(struct _GS_VECTOR3 *vertexptr) {
    GS_BlendSource = vertexptr;
    return;
}

void SkinnedShader(int VertexCount,short *pIndexData)
{
    struct _GS_VERTEXSKIN *inputvert;
    short *IndexPtr;
    int i;
    struct _GS_VERTEXNORM *outputvert;
#ifdef PORT
    extern int port_gs_skin_fused(void);
    /* fused skin + transform, one per referenced vertex (gx_gl.c) */
    if (port_gs_skin_fused()) {
        extern s32 port_gs_tskin_desc(u32 *constcol);
        u32 shadowcol = 0;
        s32 lit = port_gs_tskin_desc(&shadowcol);
        extern void port_gs_skin_draw(int n, const short *idx, const void *srcverts, const void *blendsrc,
                                      const float *skinmtx, float one, int lit, u32 constcol);
        if (VertexCount > MaxSkinVerts) MaxSkinVerts = VertexCount;
        SkinLights = 1;
        port_gs_skin_draw(VertexCount, pIndexData, GS_SkinVertexSource, NULL, (const float *)CV_SKINMTX, c_one, lit, shadowcol);
        SkinLights = 0;
        return;
    }
#endif

    outputvert = (struct _GS_VERTEXNORM *)TVertices;
    DBTimerStart(0x1b);
    IndexPtr = pIndexData;
    if (VertexCount > MaxSkinVerts) {
        MaxSkinVerts = VertexCount;
    }
        for(i = 0;  i < VertexCount; i++, outputvert++, IndexPtr++) {
            inputvert = &GS_SkinVertexSource[(int)*IndexPtr];
            if (inputvert->weights[0] == 1.0f) {
                VecMatMulAndWeight1(outputvert,inputvert,
                                    &CV_SKINMTX[(int)inputvert->indexes[0]]);
            }
            else {
                VecMatMulAndWeight3((struct nuvec_s*)outputvert,(float*)inputvert,
                                    &CV_SKINMTX[(int)inputvert->indexes[0]],
                                    &CV_SKINMTX[(int)inputvert->indexes[1]],
                                    &CV_SKINMTX[(int)inputvert->indexes[2]],
                                    inputvert->weights,&c_one);
            }
        }
    DBTimerEnd(0x1b);
    SkinLights = 1;
    GS_DrawTriListTSkin(TVertices,VertexCount,GS_SkinVertexSource,pIndexData);
    SkinLights = 0;
    return;
}



void SkinnedShaderBlend(int param_1,short *param_2)
{
  struct _GS_VERTEXSKIN *inputvert;
  short *IndexPtr;
  int i;
  struct _GS_VERTEXNORM* outputvert;
#ifdef PORT
    extern int port_gs_skin_fused(void);
    /* fused skin + transform, one per referenced vertex (gx_gl.c) */
    if (port_gs_skin_fused()) {
        extern s32 port_gs_tskin_desc(u32 *constcol);
        u32 shadowcol = 0;
        s32 lit = port_gs_tskin_desc(&shadowcol);
        extern void port_gs_skin_draw(int n, const short *idx, const void *srcverts, const void *blendsrc,
                                      const float *skinmtx, float one, int lit, u32 constcol);
        if (param_1 > MaxSkinVerts) MaxSkinVerts = param_1;
        SkinLights = 1;
        port_gs_skin_draw(param_1, param_2, GS_SkinVertexSource, GS_BlendSource, (const float *)CV_SKINMTX, c_one, lit, shadowcol);
        SkinLights = 0;
        return;
    }
#endif

  outputvert = (struct _GS_VERTEXNORM*)TVertices;
  DBTimerStart(0x1c);
  IndexPtr = param_2;
  if (param_1 > MaxSkinVerts) {
    MaxSkinVerts = param_1;
  }
        for(i = 0;  i < param_1; i++, outputvert++, IndexPtr++) {
              inputvert = GS_SkinVertexSource + *IndexPtr;
            if (inputvert->weights[0] == 1.0f) {
                VecMatMulAndWeight1(outputvert,&GS_BlendSource[*IndexPtr],
                                    &CV_SKINMTX[(int)inputvert->indexes[0]]);
            }
            else {
                VecMatMulAndWeight3((struct nuvec_s*)outputvert,(float*)&GS_BlendSource[*IndexPtr],
                                    &CV_SKINMTX[(int)inputvert->indexes[0]],
                                    &CV_SKINMTX[(int)inputvert->indexes[1]],
                                    &CV_SKINMTX[(int)inputvert->indexes[2]],
                                    inputvert->weights,&c_one);
            }

        }
  DBTimerEnd(0x1c);
  SkinLights = 1;
  GS_DrawTriListTSkin(TVertices,param_1,GS_SkinVertexSource,param_2);
  SkinLights = 0;
  return;
}

