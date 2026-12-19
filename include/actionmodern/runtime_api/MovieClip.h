#pragma once

#include <recomp.h>
#include <base.h>

#define MC_EXTDATA_OF(o, member) (((MovieClipData*) o->extra_data)->member)

typedef struct
{
	BaseExtData base;
	
	u16 char_id;
	ASObject* _parent;
	size_t parent_depth;
	
	size_t max_depth;
	
	ASObject* transform;
	
	u32 transform_id;
	
	ASObject** children;
	size_t display_list_capacity;
	
	bool has_tris;
	u32 tri_count;
	u32* tris;
	
	u32 bitmap_at;
	bool is_textfield;
	
	f64 _rotation;
	f64 _x;
	f64 _y;
	f64 _xscale;
	f64 _yscale;
	
	bool _multiline;
	bool _visible;
} MovieClipData;

void MovieClip_new(SWFAppContext* app_context, ASObject* this, u32 num_args);

ASObject* MovieClip_create(SWFAppContext* app_context);
void MovieClip_setExtData(SWFAppContext* app_context, ASObject* this);
void MovieClip_applyTransformsParents(SWFAppContext* app_context, ASObject* this, f32* mat);
void MovieClip_placeObject2_internal(SWFAppContext* app_context, ASObject* this, u32 depth, u32 char_id, u32 transform_id);

void MovieClip_attachBitmap(SWFAppContext* app_context, ASObject* this, u32 num_args);
void MovieClip_createTextField(SWFAppContext* app_context, ASObject* this, u32 num_args);
void MovieClip_createEmptyMovieClip(SWFAppContext* app_context, ASObject* this, u32 num_args);
void MovieClip_removeMovieClip(SWFAppContext* app_context, ASObject* this, u32 num_args);
void MovieClip_destroy(SWFAppContext* app_context, ASObject* this);

bool MovieClip_getMember(SWFAppContext* app_context, ASObject* this, u32 string_id, ActionVar* out_v);
bool MovieClip_setMember(SWFAppContext* app_context, ASObject* this, u32 string_id, ActionVar* v);