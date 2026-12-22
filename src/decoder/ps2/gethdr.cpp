#include "common.h"
#include "mpeg2dec.h"

// The MPEG-2 reference decoder's header parser (mpeg2decode's gethdr.c; the file name is the reference decoder's).
// The PS2 build compiled it as C++: its call to Error is mangled, its own functions keep C names (mpeg2dec.h).

// The reference decoder's globals (global.h), defined here, where retail has them: this unit's .bss holds them in
// global.h's order, from Coded_Picture_Width (0x005094D4) to True_Framenum (0x0050A098). block_count and
// Second_Field are the reference decoder's names for the two words the PS2 build never uses.
int Coded_Picture_Width; // the coded width and height, and half of each
int Coded_Picture_Height;
int Chroma_Width;
int Chroma_Height;
int block_count; // not used by the PS2 build
int Second_Field; // not used by the PS2 build
int profile;
int level;
int horizontal_size;
int vertical_size;
int mb_width; // the width and height in macroblocks
int mb_height;
float bit_rate;   // bit rate in bits per second (value * 400)
float frame_rate;
int aspect_ratio_information;
int frame_rate_code;
int bit_rate_value;
int vbv_buffer_size;
int constrained_parameters_flag;
int profile_and_level_indication;
int progressive_sequence;
int chroma_format;
int low_delay;
int frame_rate_extension_n;
int frame_rate_extension_d;
int video_format;
int color_description;
int color_primaries;
int transfer_characteristics;
int matrix_coefficients;
int display_horizontal_size;
int display_vertical_size;
int temporal_reference;
int picture_coding_type;
int vbv_delay;
int full_pel_forward_vector;
int forward_f_code;
int full_pel_backward_vector;
int backward_f_code;
int f_code[2][2];
int intra_dc_precision;
int picture_structure; // 3: a frame picture
int top_field_first;
int frame_pred_frame_dct;
int concealment_motion_vectors;
int intra_vlc_format;
int repeat_first_field;
int chroma_420_type;
int progressive_frame;
int composite_display_flag;
int v_axis;
int field_sequence;
int sub_carrier;
int burst_amplitude;
int sub_carrier_phase;
int frame_center_horizontal_offset[3];
int frame_center_vertical_offset[3];
int layer_id;
int lower_layer_prediction_horizontal_size;
int lower_layer_prediction_vertical_size;
int horizontal_subsampling_factor_m;
int horizontal_subsampling_factor_n;
int vertical_subsampling_factor_m;
int vertical_subsampling_factor_n;
int lower_layer_temporal_reference;
int lower_layer_horizontal_offset;
int lower_layer_vertical_offset;
int spatial_temporal_weight_code_table_index;
int lower_layer_progressive_frame;
int lower_layer_deinterlaced_field_select;
int copyright_flag;
int copyright_identifier;
int original_or_copy;
int copyright_number_1;
int copyright_number_2;
int copyright_number_3;
int drop_flag;
int hour;
int minute;
int sec;
int frame;
int closed_gop;
int broken_link;
layer_data base;
layer_data* ld;
int D_0050A08C; // three unused words between ld and True_Framenum (unnamed)
int D_0050A090;
int D_0050A094;
int True_Framenum;
// Update_Temporal_Reference_Tacking_Data's two statics (the reference decoder's names).
extern int temporal_reference_wrap;
extern int temporal_reference_old;


// The reference decoder's tables (global.h), defined here.
// The zigzag and alternate scan orders.
unsigned char scan[2][64] = {
    {
        0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5,
        12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
        35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
        58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
    },
    {
        0, 8, 16, 24, 1, 9, 2, 10, 17, 25, 32, 40, 48, 56, 57, 49,
        41, 33, 26, 18, 3, 11, 4, 12, 19, 27, 34, 42, 50, 58, 35, 43,
        51, 59, 20, 28, 5, 13, 6, 14, 21, 29, 36, 44, 52, 60, 37, 45,
        53, 61, 22, 30, 7, 15, 23, 31, 38, 46, 54, 62, 39, 47, 55, 63,
    },
};
// The default intra matrix.
unsigned char default_intra_quantizer_matrix[64] = {
    8, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83,
};
unsigned char Non_Linear_quantizer_scale[32] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22,
    24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112,
};
// The colour conversion coefficients by matrix_coefficients (Inverse_Table_6_9 in the reference decoder's store.c);
// nothing refers to it.
int Inverse_Table_6_9[8][4] = {
    { 117504, 138453, 13954, 34903 },
    { 117504, 138453, 13954, 34903 },
    { 104597, 132201, 25675, 53279 },
    { 104597, 132201, 25675, 53279 },
    { 104448, 132798, 24759, 53109 },
    { 104597, 132201, 25675, 53279 },
    { 104597, 132201, 25675, 53279 },
    { 117579, 136230, 16907, 35559 },
};
// gethdr.c's statics (the reference decoder's names).
int Temporal_Reference_Base = 0;
int True_Framenum_max = -1;
int Temporal_Reference_GOP_Reset = 0;
// The frame rate for each code.
float frame_rate_Table[16] = {
    0.0f, 22.9770222f, 24.0f, 25.0f, 29.9700298f, 30.0f, 50.0f, 59.9400597f,
    60.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f,
};

// The marker bit labels and error messages.
extern char D_00495450[]; // "sequence_header()"
extern char D_00495468[]; // "group_of_pictures_header()"
extern char D_004954B8[]; // "sequence_extension"
extern char D_004954D0[]; // "sequence_display_extension"
extern char D_004954F0[]; // "sequence_scalable_extension()"
extern char D_00495510[]; // "temporal scalability not implemented\n"
extern char D_00495538[]; // "picture_display_extension, first marker bit"
extern char D_00495568[]; // "picture_display_extension, second marker bit"
extern char D_00495598[]; // "picture_spatial_scalable_extension(), first marker bit"
extern char D_004955D0[]; // "picture_spatial_scalable_extension(), second marker bit"
extern char D_00495608[];
extern char D_00495630[];
extern char D_00495658[];
extern char D_00495688[];

void sequence_header(void);
void group_of_pictures_header(void);
void picture_header(void);
void extension_and_user_data(void);
void sequence_extension(void);
void sequence_display_extension(void);
void quant_matrix_extension(void);
void sequence_scalable_extension(void);
void picture_display_extension(void);
void picture_coding_extension(void);
void picture_spatial_scalable_extension(void);
void picture_temporal_scalable_extension(void);
int extra_bit_information(void);
void user_data(void);
void copyright_extension(void);
void Update_Temporal_Reference_Tacking_Data(void);

INCLUDE_ASM("decoder/ps2/gethdr", Get_Hdr);
#ifdef SKIP_ASM
// Reads headers up to the next picture header (1) or the sequence end code (0).
int Get_Hdr(void)
{
    for (;;) {
        next_start_code();
        switch ((int)Get_Bits32()) {
        case 0x1B3:
            sequence_header();
            break;
        case 0x1B8:
            group_of_pictures_header();
            break;
        case 0x100:
            picture_header();
            return 1;
        case 0x1B7:
            return 0;
        }
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", next_start_code);
#ifdef SKIP_ASM
// Aligns to a byte and skips bytes until the next 24 bits are 1.
void next_start_code(void)
{
    Flush_Buffer(ld->Incnt & 7);
    while (Show_Bits(24) != 1) {
        Flush_Buffer(8);
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", sequence_header__Fv);
#ifdef SKIP_ASM
// Parses an MPEG sequence header: the picture size, aspect ratio, frame rate, bit rate, buffer size and the quantiser
// matrices (read in zigzag order, or the defaults), then the extension and user data that follow.
void sequence_header(void)
{
    int i;
    int pos = (int)ld->Rdptr; /* the reference decoder reads the bit position for a trace; unused */
    horizontal_size = Get_Bits(12);
    vertical_size = Get_Bits(12);
    aspect_ratio_information = Get_Bits(4);
    frame_rate_code = Get_Bits(4);
    bit_rate_value = Get_Bits(18);
    marker_bit(D_00495450);
    vbv_buffer_size = Get_Bits(10);
    constrained_parameters_flag = Get_Bits(1);
    if ((ld->load_intra_quantizer_matrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[scan[0][i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[i] = default_intra_quantizer_matrix[i];
        }
    }
    if ((ld->load_non_intra_quantizer_matrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[scan[0][i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        ld->chroma_intra_quantizer_matrix[i] = ld->intra_quantizer_matrix[i];
        ld->chroma_non_intra_quantizer_matrix[i] = ld->non_intra_quantizer_matrix[i];
    }
    extension_and_user_data();
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", group_of_pictures_header__Fv);
#ifdef SKIP_ASM
void group_of_pictures_header(void)
{
    if (ld == &base) {
        Temporal_Reference_Base = True_Framenum_max + 1;
        Temporal_Reference_GOP_Reset = 1;
    }
    drop_flag = Get_Bits(1);
    hour = Get_Bits(5);
    minute = Get_Bits(6);
    marker_bit(D_00495468);
    sec = Get_Bits(6);
    frame = Get_Bits(6);
    closed_gop = Get_Bits(1);
    broken_link = Get_Bits(1);
    extension_and_user_data();
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", picture_header__Fv);
#ifdef SKIP_ASM
void picture_header(void)
{
    ld->pict_scal = 0;
    temporal_reference = Get_Bits(0xA);
    picture_coding_type = Get_Bits(3);
    vbv_delay = Get_Bits(0x10);
    if ((unsigned int)(picture_coding_type - 2) < 2) {
        full_pel_forward_vector = Get_Bits(1);
        forward_f_code = Get_Bits(3);
    }
    if (picture_coding_type == 3) {
        full_pel_backward_vector = Get_Bits(1);
        backward_f_code = Get_Bits(3);
    }
    extra_bit_information();
    extension_and_user_data();
    Update_Temporal_Reference_Tacking_Data();
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", slice_header);
#ifdef SKIP_ASM
int slice_header(void)
{
    int result;
    int value;
    if (ld->MPEG2_Flag && vertical_size > 0xAF0) {
        result = Get_Bits(3);
    } else {
        result = 0;
    }
    if (ld->scalable_mode == 1) {
        ld->priority_breakpoint = Get_Bits(7);
    }
    value = Get_Bits(5);
    layer_data* layer = ld;
    int scale;
    if (layer->MPEG2_Flag) {
        if (layer->q_scale_type) {
            scale = Non_Linear_quantizer_scale[value];
        } else {
            scale = value << 1;
        }
    } else {
        scale = value;
    }
    layer->quantizer_scale = scale;
    if (Get_Bits(1)) {
        ld->intra_slice = Get_Bits(1);
        Get_Bits(1);
        Get_Bits(6);
        extra_bit_information();
    } else {
        ld->intra_slice = 0;
    }
    return result;
}
#endif

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495450);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495454);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495468);

INCLUDE_ASM("decoder/ps2/gethdr", extension_and_user_data__Fv);
#ifdef SKIP_ASM
// Parses the extension and user-data blocks that follow a header: aligns to the next start code, then while it is an
// extension (0x1B5) dispatches on its 4-bit id, for user data (0x1B2) skips it.
void extension_and_user_data(void)
{
    unsigned int code;
    next_start_code();
    while ((code = Show_Bits(0x20)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            Flush_Buffer32();
            switch (Get_Bits(4)) {
            case 1:
                sequence_extension();
                break;
            case 2:
                sequence_display_extension();
                break;
            case 3:
                quant_matrix_extension();
                break;
            case 5:
                sequence_scalable_extension();
                break;
            case 6:
                break;
            case 7:
                picture_display_extension();
                break;
            case 8:
                picture_coding_extension();
                break;
            case 9:
                picture_spatial_scalable_extension();
                break;
            case 10:
                picture_temporal_scalable_extension();
                break;
            case 4:
                copyright_extension();
                break;
            }
            next_start_code();
        } else {
            Flush_Buffer32();
            user_data();
        }
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", sequence_extension__Fv);
#ifdef SKIP_ASM
// Parses an MPEG-2 sequence extension: profile and level, chroma format, the size, bit rate and buffer extensions,
// and the frame rate as the code's rate scaled by (n + 1) / (d + 1).
void sequence_extension(void)
{
    int horizontalExtension;
    int verticalExtension;
    int bitRateExtension;
    int vbvExtension;
    layer_data* layer = ld;
    layer->MPEG2_Flag = 1;
    layer->scalable_mode = 0;
    layer_id = 0;
    profile_and_level_indication = Get_Bits(8);
    progressive_sequence = Get_Bits(1);
    chroma_format = Get_Bits(2);
    horizontalExtension = Get_Bits(2);
    verticalExtension = Get_Bits(2);
    bitRateExtension = Get_Bits(12);
    marker_bit(D_004954B8);
    vbvExtension = Get_Bits(8);
    low_delay = Get_Bits(1);
    frame_rate_extension_n = Get_Bits(2);
    frame_rate_extension_d = Get_Bits(5);
    frame_rate = frame_rate_Table[frame_rate_code] * ((float)(frame_rate_extension_n + 1) / (float)(frame_rate_extension_d + 1));
    if ((profile_and_level_indication >> 7) & 1) {
        if ((profile_and_level_indication & 0xF) == 5) {
            profile = 133;
            level = 8;
        }
    } else {
        profile = profile_and_level_indication >> 4;
        level = profile_and_level_indication & 0xF;
    }
    horizontal_size = (horizontalExtension << 12) | (horizontal_size & 0xFFF);
    vertical_size = (verticalExtension << 12) | (vertical_size & 0xFFF);
    bit_rate_value = bit_rate_value + (bitRateExtension << 18);
    bit_rate = bit_rate_value * 400.0f;
    vbv_buffer_size = vbv_buffer_size + (vbvExtension << 10);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", sequence_display_extension__Fv);
#ifdef SKIP_ASM
// Parses an MPEG-2 sequence display extension: video format, the optional colour description and the display size.
void sequence_display_extension(void)
{
    video_format = Get_Bits(3);
    color_description = Get_Bits(1);
    if (color_description != 0) {
        color_primaries = Get_Bits(8);
        transfer_characteristics = Get_Bits(8);
        matrix_coefficients = Get_Bits(8);
    }
    display_horizontal_size = Get_Bits(0xE);
    marker_bit(D_004954D0);
    display_vertical_size = Get_Bits(0xE);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", quant_matrix_extension__Fv);
#ifdef SKIP_ASM
// Parses an MPEG-2 quant matrix extension: for each of the four load flags that is set it reads 64 8-bit values in
// zigzag order; a luma matrix also replaces its chroma matrix.
void quant_matrix_extension(void)
{
    layer_data** reader = &ld;
    {
        unsigned int loadFlag = Get_Bits(1);
        (*reader)->load_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[0][i];
                layer_data* layer = ld;
                layer->intra_quantizer_matrix[k] = value;
                layer->chroma_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_non_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[0][i];
                layer_data* layer = ld;
                layer->non_intra_quantizer_matrix[k] = value;
                layer->chroma_non_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_chroma_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[0][i];
                layer_data* layer = ld;
                layer->chroma_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_chroma_non_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[0][i];
                layer_data* layer = ld;
                layer->chroma_non_intra_quantizer_matrix[k] = value;
            }
        }
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", sequence_scalable_extension__Fv);
#ifdef SKIP_ASM
// Parses an MPEG-2 sequence scalable extension.
void sequence_scalable_extension(void)
{
    ld->scalable_mode = Get_Bits(2) + 1;
    layer_id = Get_Bits(4);
    if (ld->scalable_mode == 2) {
        lower_layer_prediction_horizontal_size = Get_Bits(0xE);
        marker_bit(D_004954F0);
        lower_layer_prediction_vertical_size = Get_Bits(0xE);
        horizontal_subsampling_factor_m = Get_Bits(5);
        horizontal_subsampling_factor_n = Get_Bits(5);
        vertical_subsampling_factor_m = Get_Bits(5);
        vertical_subsampling_factor_n = Get_Bits(5);
    }
    if (ld->scalable_mode == 4) {
        Error(D_00495510);
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", picture_display_extension__Fv);
#ifdef SKIP_ASM
// Parses an MPEG-2 picture display extension: the number of frame centre offsets depends on the sequence and picture
// structure, each one is two 16-bit values.
void picture_display_extension(void)
{
    int n;
    int i;
    if (progressive_sequence != 0) {
        if (repeat_first_field == 0) {
            n = 1;
        } else {
            n = top_field_first != 0 ? 3 : 2;
        }
    } else if (picture_structure != 3) {
        n = 1;
    } else {
        n = repeat_first_field != 0 ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        frame_center_horizontal_offset[i] = Get_Bits(0x10);
        marker_bit(D_00495538);
        frame_center_vertical_offset[i] = Get_Bits(0x10);
        marker_bit(D_00495568);
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", picture_coding_extension__Fv);
#ifdef SKIP_ASM
void picture_coding_extension(void)
{
    f_code[0][0] = Get_Bits(4);
    f_code[0][1] = Get_Bits(4);
    f_code[1][0] = Get_Bits(4);
    f_code[1][1] = Get_Bits(4);
    intra_dc_precision = Get_Bits(2);
    picture_structure = Get_Bits(2);
    top_field_first = Get_Bits(1);
    frame_pred_frame_dct = Get_Bits(1);
    concealment_motion_vectors = Get_Bits(1);
    ld->q_scale_type = Get_Bits(1);
    intra_vlc_format = Get_Bits(1);
    ld->alternate_scan = Get_Bits(1);
    repeat_first_field = Get_Bits(1);
    chroma_420_type = Get_Bits(1);
    progressive_frame = Get_Bits(1);
    composite_display_flag = Get_Bits(1);
    if (composite_display_flag) {
        v_axis = Get_Bits(1);
        field_sequence = Get_Bits(3);
        sub_carrier = Get_Bits(1);
        burst_amplitude = Get_Bits(7);
        sub_carrier_phase = Get_Bits(8);
    }
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", picture_spatial_scalable_extension__Fv);
#ifdef SKIP_ASM
// Reads an MPEG-2 picture spatial scalable extension: the lower layer's temporal reference, its signed 15-bit
// horizontal and vertical offsets (each followed by a checked marker bit), the spatial-temporal weight table index and
// two lower-layer field flags.
void picture_spatial_scalable_extension(void)
{
    ld->pict_scal = 1;
    lower_layer_temporal_reference = Get_Bits(10);
    marker_bit(D_00495598);
    lower_layer_horizontal_offset = Get_Bits(0xF);
    if (lower_layer_horizontal_offset >= 0x4000) {
        lower_layer_horizontal_offset -= 0x8000;
    }
    marker_bit(D_004955D0);
    lower_layer_vertical_offset = Get_Bits(0xF);
    if (lower_layer_vertical_offset >= 0x4000) {
        lower_layer_vertical_offset -= 0x8000;
    }
    spatial_temporal_weight_code_table_index = Get_Bits(2);
    lower_layer_progressive_frame = Get_Bits(1);
    lower_layer_deinterlaced_field_select = Get_Bits(1);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", picture_temporal_scalable_extension__Fv);
#ifdef SKIP_ASM
void picture_temporal_scalable_extension(void)
{
    Error(D_00495608);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", extra_bit_information__Fv);
#ifdef SKIP_ASM
// Skips bytes while Get_Bits1 is nonzero; returns how many.
int extra_bit_information(void)
{
    int count = 0;
    while (Get_Bits1()) {
        Flush_Buffer(8);
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", marker_bit);
#ifdef SKIP_ASM
void marker_bit(char* text)
{
    Get_Bits(1);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", user_data__Fv);
#ifdef SKIP_ASM
void user_data(void)
{
    next_start_code();
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", copyright_extension__Fv);
#ifdef SKIP_ASM
void copyright_extension(void)
{
    copyright_flag = Get_Bits(1);
    copyright_identifier = Get_Bits(8);
    original_or_copy = Get_Bits(1);
    Get_Bits(7);
    marker_bit(D_00495630);
    copyright_number_1 = Get_Bits(0x14);
    marker_bit(D_00495658);
    copyright_number_2 = Get_Bits(0x16);
    marker_bit(D_00495688);
    copyright_number_3 = Get_Bits(0x16);
}
#endif

INCLUDE_ASM("decoder/ps2/gethdr", Update_Temporal_Reference_Tacking_Data__Fv);
#ifdef SKIP_ASM
void Update_Temporal_Reference_Tacking_Data(void)
{
    if (ld != &base) {
        return;
    }
    if (picture_coding_type != 3) {
        int previous = temporal_reference_old;
        if (temporal_reference != previous) {
            if (temporal_reference_wrap) {
                temporal_reference_wrap = 0;
                Temporal_Reference_Base += 0x400;
            }
            if (temporal_reference < previous && !Temporal_Reference_GOP_Reset) {
                temporal_reference_wrap = 1;
            }
            Temporal_Reference_GOP_Reset = 0;
            temporal_reference_old = temporal_reference;
        }
    }
    True_Framenum = Temporal_Reference_Base + temporal_reference;
    if (temporal_reference_wrap && temporal_reference_old >= temporal_reference) {
        True_Framenum += 0x400;
    }
    True_Framenum_max = True_Framenum_max < True_Framenum ? True_Framenum : True_Framenum_max;
}
#endif

INCLUDE_RODATA("decoder/ps2/gethdr", D_004954B8);

INCLUDE_RODATA("decoder/ps2/gethdr", D_004954D0);

INCLUDE_RODATA("decoder/ps2/gethdr", D_004954F0);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495510);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495538);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495568);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495598);

INCLUDE_RODATA("decoder/ps2/gethdr", D_004955D0);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495608);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495630);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495658);

INCLUDE_RODATA("decoder/ps2/gethdr", D_00495688);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int temporal_reference_wrap = 0;
int temporal_reference_old = 0;
#endif
