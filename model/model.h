/*
* ImagiNet Compiler 5.8.4058.65534+2086be580e5c8260bb44a880b40dd974819eed5e
* Copyright © 2023- Imagimob AB, All Rights Reserved.
* 
* Generated at 07/04/2026 11:52:52 UTC. Any changes will be lost.
* 
* Model ID  5a88ae4f-d4a0-4a44-9991-d8545bb12ccf
* 
* Memory    Size                      Efficiency
* Buffers   351300 bytes (RAM)        100 %
* State     885776 bytes (RAM)        100 %
* Readonly  1719168 bytes (Flash)     100 %
* 
* Exported functions:
* 
*  @param data_in Input features. Input uint8_t[320,320,3].
*  @param data_out Output features. Output float[8,10] — after NMS: max 8 detections × 10 features.
*  void IMAI_compute(const uint8_t *data_in, float *data_out);
* 
*  @description: Closes and flushes streams, free any heap allocated memory.
*  void IMAI_finalize(void);
* 
*  @description: Initializes buffers to initial state.
*  @return IPWIN_RET_SUCCESS (0) or IPWIN_RET_NODATA (-1), IPWIN_RET_ERROR (-2), IPWIN_RET_STREAMEND (-3)
*  int IMAI_init(void);
* 
* 
* Disclaimer:
*   The generated code relies on the optimizations done by the C compiler.
*   For example many for-loops of length 1 must be removed by the optimizer.
*   This can only be done if the functions are inlined and simplified.
*   Check disassembly if unsure.
*   tl;dr Compile using gcc with -O3 or -Ofast
* 
* Notes:
* 	-> This code was generated with DEEPCRAFT™ Model Converter using:
* 		ml-coretools 3.0.0.9006.
* 		tensorflow 2.19.0.
* 		ethos-u-vela 4.3.0.
* 	-> This code requires the following Modus Toolbox libraries (add them to your
* 	project using the Library Manager):
* 		ml-middleware 3.1.0.
* 		ml-tflite-micro 3.1.0.
*/

#include <stdbool.h>
#include <stdint.h>
#include "mtb_ml_model.h"
#define IMAI_API_FUNCTION

typedef int8_t q7_t;         // 8-bit fractional data type in Q1.7 format.
typedef int16_t q15_t;       // 16-bit fractional data type in Q1.15 format.
typedef int32_t q31_t;       // 32-bit fractional data type in Q1.31 format.
typedef int64_t q63_t;       // 64-bit fractional data type in Q1.63 format.

// Model GUID (16 bytes)
#define IMAI_MODEL_ID {0x4f, 0xae, 0x88, 0x5a, 0xa0, 0xd4, 0x44, 0x4a, 0x99, 0x91, 0xd8, 0x54, 0x5b, 0xb1, 0x2c, 0xcf}


// First nibble is bit encoding, second nibble is number of bytes
#define IMAGINET_TYPES_NONE	(0x0)
#define IMAGINET_TYPES_FLOAT32	(0x14)
#define IMAGINET_TYPES_FLOAT64	(0x18)
#define IMAGINET_TYPES_INT8	(0x21)
#define IMAGINET_TYPES_INT16	(0x22)
#define IMAGINET_TYPES_INT32	(0x24)
#define IMAGINET_TYPES_INT64	(0x28)
#define IMAGINET_TYPES_Q7	(0x31)
#define IMAGINET_TYPES_Q15	(0x32)
#define IMAGINET_TYPES_Q31	(0x34)
#define IMAGINET_TYPES_BOOL	(0x41)
#define IMAGINET_TYPES_STRING	(0x54)
#define IMAGINET_TYPES_D8	(0x61)
#define IMAGINET_TYPES_D16	(0x62)
#define IMAGINET_TYPES_D32	(0x64)
#define IMAGINET_TYPES_UINT8	(0x71)
#define IMAGINET_TYPES_UINT16	(0x72)
#define IMAGINET_TYPES_UINT32	(0x74)
#define IMAGINET_TYPES_UINT64	(0x78)

// data_in [320,320,3] (307200 bytes)
#define IMAI_DATA_IN_RANK (3)
#define IMAI_DATA_IN_SHAPE (((int[]){3, 320, 320})
#define IMAI_DATA_IN_COUNT (307200)
#define IMAI_DATA_IN_TYPE uint8_t
#define IMAI_DATA_IN_TYPE_ID IMAGINET_TYPES_UINT8
#define IMAI_DATA_IN_SHIFT 0
#define IMAI_DATA_IN_OFFSET 0
#define IMAI_DATA_IN_SCALE 1
#define IMAI_DATA_IN_SYMBOLS { }

// data_out [8,10] (80 floats = 320 bytes) — after NMS: max 8 detections × 10 features
// Layout: output[feature_idx * 8 + detection_idx] (column-major), where features are:
//   [x, y, w, h, Open Eye, Closed Eye, (unused), (unused), (unused), detection_flag]
#define IMAI_DATA_OUT_RANK (2)
#define IMAI_DATA_OUT_SHAPE (((int[]){8, 10})
#define IMAI_DATA_OUT_COUNT (80)
#define IMAI_DATA_OUT_TYPE float
#define IMAI_DATA_OUT_TYPE_ID IMAGINET_TYPES_FLOAT32
#define IMAI_DATA_OUT_SHIFT 0
#define IMAI_DATA_OUT_OFFSET 0
#define IMAI_DATA_OUT_SCALE 1
#define IMAI_DATA_OUT_SYMBOLS { "x", "y", "width", "height", "Open Eye", "Closed Eye", "", "", "", "detection_flag" }

#define IMAI_KEY_MAX (6)

// Return codes
#define IMAI_RET_SUCCESS 0
#define IMAI_RET_NODATA -1
#define IMAI_RET_ERROR -2
#define IMAI_RET_STREAMEND -3

#define IPWIN_RET_SUCCESS 0
#define IPWIN_RET_NODATA -1
#define IPWIN_RET_ERROR -2
#define IPWIN_RET_STREAMEND -3

// Exported methods
void IMAI_compute(const uint8_t *restrict data_in, float *restrict data_out);
void IMAI_finalize(void);
int IMAI_init(void);

// Implement this method to perform profiling	
void IMAI_hook_region(bool entered, int32_t region_id);

// Symbol IMAI_PROFILING must be defined to enable profiling of models
void IMAI_mtb_models_profile_log();
void IMAI_mtb_models_print_info();
#define IMAI_MAX_MTB_MODELS 4
extern int32_t IMAI_mtb_models_count;
extern mtb_ml_model_t* IMAI_mtb_models[IMAI_MAX_MTB_MODELS];

// Profiling regions
#ifdef IMAI_PROFILING
    #define IMAI_REGIONS_COUNT 2
    #define IMAI_REGIONS_NAMES {\
    	"YOLOV5N-LEGACY-SIZE320-BATCH16-EPOCH100_INT8_INT8X8",\
    	"DEQUANTIZE",\
    }
    typedef enum {
    	IMAI_YOLOV5N_LEGACY_SIZE320_BATCH16_EPOCH100_INT8_INT8X8 = 0,
    	IMAI_DEQUANTIZE = 1,
    } IMAI_Region_t;
#else
    #define IMAI_REGIONS_COUNT 0
    #define IMAI_REGIONS_NAMES {}
    typedef enum {IMAI_REGIONS_EMPTY} IMAI_Region_t;
#endif

typedef enum {
    IMAI_PARAM_UNDEFINED = 0,
    IMAI_PARAM_INPUT = 1,
    IMAI_PARAM_OUTPUT = 2,
    IMAI_PARAM_REFERENCE = 3,
    IMAI_PARAM_HANDLE = 7,
} IMAI_param_attrib;

typedef char *label_text_t;

typedef struct {
    char* name;
    int size;
    label_text_t *labels;
} IMAI_shape_dim;

typedef struct {
    char* name;
    IMAI_param_attrib attrib;
    int32_t rank;
    IMAI_shape_dim *shape;
    int32_t count;
    int32_t type_id;
    float frequency;
    int shift;
    float scale;
    long offset;
} IMAI_param_def;

typedef enum {
    IMAI_FUNC_ATTRIB_NONE = 0,
    IMAI_FUNC_ATTRIB_CAN_FAIL = 1,
    IMAI_FUNC_ATTRIB_PUBLIC = 2,
    IMAI_FUNC_ATTRIB_INIT = 4,
    IMAI_FUNC_ATTRIB_DESTRUCTOR = 8,
} IMAI_func_attrib;

typedef struct {
    char* name;
    char* description;
    void* fn_ptr;
    IMAI_func_attrib attrib;
    int32_t param_count;
    IMAI_param_def *param_list;
} IMAI_func_def;

typedef struct {
    uint32_t size;
    uint32_t peak_usage;
} IMAI_mem_usage;

typedef enum {
    IMAI_API_TYPE_UNDEFINED = 0,
    IMAI_API_TYPE_FUNCTION = 1,
    IMAI_API_TYPE_QUEUE = 2,
    IMAI_API_TYPE_QUEUE_TIME = 3,
    IMAI_API_TYPE_USER_DEFINED = 4,
} IMAI_api_type;

typedef struct {
    uint32_t api_ver;
    uint8_t id[16];
    IMAI_api_type api_type;
    char* prefix;
    IMAI_mem_usage buffer_mem;
    IMAI_mem_usage static_mem;
    IMAI_mem_usage readonly_mem;
    int32_t func_count;
    IMAI_func_def *func_list;
} IMAI_api_def;

IMAI_api_def *IMAI_api(void);

