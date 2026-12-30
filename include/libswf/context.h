#pragma once

#include <character.h>
#include <object_struct.h>
#include <variables.h>
#include <swap_vector.h>
#include <utils_lock.h>

#define MAX_SCOPE_DEPTH 17

typedef struct SWFAppContext SWFAppContext;

typedef void (*frame_func)(SWFAppContext* app_context);
typedef void (*action_func)(SWFAppContext* app_context);

extern frame_func frame_funcs[];

typedef struct O1HeapInstance O1HeapInstance;

typedef struct SWFAppContext
{
	char* stack;
	u32 sp;
	u32 oldSP;
	
	u8 version;
	
	frame_func* frame_funcs;
	
	Character* dictionary;
	size_t dictionary_capacity;
	
	SwapVector all_strings;
	
	char** str_table;
	u32* str_len_table;
	
	VarCtx var_ctx;
	
	int width;
	int height;
	
	const float* stage_to_ndc;
	
	O1HeapInstance* heap_instance;
	recomp_rwlock_t heap_lock;
	char* heap;
	size_t heap_size;
	
	bool stop_free;
	bool global_free_override;
	
	SwapVector active_objects;
	SwapVector reachable;
	SwapVector objects_to_test;
	SwapVector cycles;
	SwapVector objects_subbed;
	
	size_t max_string_id;
	
	ASObject* _root;
	
	u32 last_frame;
	
	u32 frame_vertices;
	
	SwapVector vertex_tasks;
	SwapVector uninv_tasks;
	SwapVector draw_tasks;
	
	SwapVector movieclip_stack;
	
	size_t frame_vertex_count;
	
	u32 start_time;
	
	ASObject* scope_chain[MAX_SCOPE_DEPTH];
	ActionVar* scope_registers[MAX_SCOPE_DEPTH];
	u32 scope_top_obj;
	
	ASObject* Object_prototype;
	ASObject* Object_constructor;
	
	ASObject* Function_constructor;
	
	ASObject* MovieClip_prototype;
	ASObject* MovieClip_constructor;
	
	ASObject* TextField_prototype;
	ASObject* TextField_constructor;
	
	ASObject* BitmapData_prototype;
	ASObject* BitmapData_constructor;
	
	size_t exported_chars_count;
	u32* exported_char_ids;
	u32* exported_string_ids;
	
	void* fbc;
	
	size_t bitmap_count;
	size_t bitmap_highest_w;
	size_t bitmap_highest_h;
	
	u32* bitmap_char_ids;
	u32* bitmap_ids;
	
	bool shape_data_exists;
	
	char* shape_data;
	size_t shape_data_size;
	char* transform_data;
	size_t transform_data_size;
	char* color_data;
	size_t color_data_size;
	char* uninv_mat_data;
	size_t uninv_mat_data_size;
	char* gradient_data;
	size_t gradient_data_size;
	char* bitmap_data;
	size_t bitmap_data_size;
	u32* glyph_data;
	size_t glyph_data_size;
	u32* text_data;
	size_t text_data_size;
	char* cxform_data;
	size_t cxform_data_size;
} SWFAppContext;