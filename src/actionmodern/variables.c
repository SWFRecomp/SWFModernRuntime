#include <string.h>

#include <map.h>
#include <common.h>
#include <action.h>
#include <variables.h>
#include <heap.h>

#define VAL(type, x) *((type*) x)

String* addStr(SWFAppContext* app_context, char* str, size_t str_size)
{
	String* str_element = HALLOC(sizeof(String) + str_size + 1);
	memcpy(str_element->str, str, str_size + 1);
	str_element->str_size = str_size;
	
	SVEC_PUSH(&app_context->all_strings, str_element);
	
	return str_element;
}

void initMap(SWFAppContext* app_context)
{
	app_context->var_ctx.var_map = hashmap_create();
	app_context->var_ctx.next_str_id = app_context->max_string_id;
	
	SVEC_INIT(&app_context->all_strings);
	SVEC_BUMP(&app_context->all_strings);
	
	for (size_t i = 1; i < app_context->max_string_id; ++i)
	{
		char* str = app_context->str_table[i];
		size_t str_size = app_context->str_len_table[i];
		
		addStr(app_context, str, str_size);
		hashmap_set(app_context->var_ctx.var_map, str, str_size, i);
	}
}

void freeMap(SWFAppContext* app_context)
{
	hashmap_free(app_context->var_ctx.var_map);
}

String* getString(SWFAppContext* app_context, u32 string_id)
{
	return app_context->all_strings.data[string_id];
}

u32 getStringId(SWFAppContext* app_context, char* str, size_t str_size)
{
	uintptr_t id;
	
	if (hashmap_get(app_context->var_ctx.var_map, str, str_size, &id))
	{
		return (u32) id;
	}
	
	id = app_context->var_ctx.next_str_id;
	app_context->var_ctx.next_str_id += 1;
	
	String* str_element = addStr(app_context, str, str_size);
	hashmap_set(app_context->var_ctx.var_map, str_element->str, str_size, id);
	
	return (u32) id;
}

void setStringFromId(SWFAppContext* app_context, ActionVar* v, u32 id)
{
	v->type = ACTION_STACK_VALUE_STRING;
	v->string_id = id;
	
	String* str = (String*) app_context->all_strings.data[id];
	v->str = str->str;
	v->str_size = str->str_size;
}

char* materializeStringList(SWFAppContext* app_context)
{
	// Get the string list
	u64* str_list = (u64*) &STACK_TOP_VALUE;
	u64 num_strings = str_list[0];
	u32 total_size = STACK_TOP_N;
	
	// Allocate heap memory for concatenated result
	char* result = (char*) HALLOC(total_size + 1);
	
	// Concatenate all strings
	char* dest = result;
	for (u64 i = 0; i < 2*num_strings; i += 2)
	{
		char* src = (char*) str_list[i + 1];
		u64 len = str_list[i + 2];
		memcpy(dest, src, len);
		dest += len;
	}
	*dest = '\0';
	
	return result;
}