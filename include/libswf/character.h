#pragma once

#include <common.h>

typedef enum
{
	CHAR_TYPE_SHAPE,
	CHAR_TYPE_FONT,
	CHAR_TYPE_TEXT,
	CHAR_TYPE_BITMAP,
} CharacterType;

typedef struct
{
	CharacterType type;
	u32 char_id;
	union
	{
		// DefineShape
		struct
		{
			u32 shape_offset;
			u32 size;
		};
		// DefineFont
		struct
		{
			u32 num_glyphs;
			u16* code_table;
		};
		// DefineText
		struct
		{
			u32 text_start;
			u32 text_size;
			u32 transform_start;
			u32 cxform_id;
		};
		// Bitmap
		struct
		{
			u32 bitmap_id;
		};
	};
} Character;