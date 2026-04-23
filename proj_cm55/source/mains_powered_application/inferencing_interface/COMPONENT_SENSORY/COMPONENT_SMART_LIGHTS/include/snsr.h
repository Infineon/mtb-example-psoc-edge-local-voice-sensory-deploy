/*
 * Copyright (c) Sensory, Inc. 2000-2025.  All Rights Reserved.
 * https://sensory.com/
 *
 * You may not use these files except in compliance with the license.
 * A copy of the license is located the "LICENSE.txt" file accompanying
 * this source. This file is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *---------------------------------------------------------------------------
 * TrulyNatural SDK
 * https://doc.sensory.com/tnl/7.6/?key=@SDK_LICENSE_KEY@
 *---------------------------------------------------------------------------
 */

#ifndef SNSR_H
#define SNSR_H

/* Compile-time constants
 * https://doc.sensory.com/tnl/7.6/api/constants/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_IS_TRULYHANDSFREE 0
#define SNSR_IS_TRULYNATURAL   1
#define SNSR_NAME          "TrulyNatural"
#define SNSR_SETTING_SZ     128
#define SNSR_VERSION       "7.6.1"
#define SNSR_VERSION_MAJOR  7
#define SNSR_VERSION_MINOR  6
#define SNSR_VERSION_PATCH  1
#define SNSR_VERSION_PRE   ""
#define SNSR_VERSION_BUILD ""
#define SNSR_VERSION_CMAKE "7.6.1.0"
#define SNSR_VERSION_ID     96
#define SNSR_VERSION_DSP   "8.5.2"


#if defined(__cplusplus)
extern "C" {
#endif

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

#if defined(_MSC_VER) && _MSC_VER < 1600
typedef unsigned __int8  uint8_t;
typedef unsigned __int16 uint16_t;
typedef unsigned __int32 uint32_t;
typedef unsigned __int64 uint64_t;
#else
#  include <stdint.h>
#endif

#if defined(__ANDROID__) && !defined(NO_ASSET)
#  include <android/asset_manager_jni.h>
#endif


#if !defined(SNSR_API) && defined(__EMSCRIPTEN__)
#  define SNSR_API __attribute__((used))
#endif

#ifndef SNSR_API
#  define SNSR_API
#endif


/* Inference
 * https://doc.sensory.com/tnl/7.6/api/inference/?key=@SDK_LICENSE_KEY@
 */

typedef enum {
    SNSR_FM_CONFIG,
    SNSR_FM_CONFIG_PRUNED,
    SNSR_FM_SUBSET_INIT,
    SNSR_FM_RUNTIME,
    SNSR_FM_SOURCE,
    SNSR_FM_SOURCE_RAM,
    SNSR_FM_SOURCE_PRUNED
} SnsrDataFormat;

typedef enum {
    SNSR_RC_OK,
    SNSR_RC_EOF,
    SNSR_RC_ERROR,
    SNSR_RC_NOT_OPEN,
    SNSR_RC_NOT_FOUND,
    SNSR_RC_NO_MEMORY,
    SNSR_RC_WRONG_MODE,
    SNSR_RC_INTERRUPTED,
    SNSR_RC_INVALID_ARG,
    SNSR_RC_INVALID_MODE,
    SNSR_RC_CANNOT_REOPEN,
    SNSR_RC_INVALID_HANDLE,
    SNSR_RC_NOT_IMPLEMENTED,
    SNSR_RC_DELIM_NOT_FOUND,
    SNSR_RC_FORMAT_NOT_SUPPORTED,
    SNSR_RC_BUFFER_OVERRUN,
    SNSR_RC_BUFFER_UNDERRUN,
    SNSR_RC_RESERVED_A,
    SNSR_RC_ARG_OUT_OF_RANGE,
    SNSR_RC_CHANNEL_EXISTS,
    SNSR_RC_CHANNEL_NOT_BUFFERED,
    SNSR_RC_CHANNEL_NOT_FOUND,
    SNSR_RC_CHANNELS_NOT_COMPATIBLE,
    SNSR_RC_CONFIGURATION_INCONSISTENT,
    SNSR_RC_CONFIGURATION_MISSING,
    SNSR_RC_CONNECTION_NOT_FOUND,
    SNSR_RC_DST_CHANNEL_NOT_FOUND,
    SNSR_RC_DST_ELEMENT_NOT_IN_BIN,
    SNSR_RC_DST_PORT_IN_USE,
    SNSR_RC_ELEMENT_ID_NOT_KNOWN,
    SNSR_RC_ELEMENT_INIT_FAILED,
    SNSR_RC_ELEMENT_INIT_INCOMPLETE,
    SNSR_RC_ELEMENT_IS_NOT_A_BIN,
    SNSR_RC_ELEMENT_NOT_IN_BIN,
    SNSR_RC_ELEMENT_NOT_ROOT_BIN,
    SNSR_RC_ELEMENT_REGISTRATION_FAILED,
    SNSR_RC_INCORRECT_SETTING_TYPE,
    SNSR_RC_LICENSE_NOT_VALID,
    SNSR_RC_LICENSE_LIMIT_EXCEEDED,
    SNSR_RC_ITERATION_LIMIT,
    SNSR_RC_ELEMENT_API_VIOLATION,
    SNSR_RC_NAME_NOT_UNIQUE,
    SNSR_RC_NOT_ENOUGH_SPACE,
    SNSR_RC_NOT_INITIALIZED,
    SNSR_RC_PUSH_FAILED,
    SNSR_RC_PUSH_DURATION_EXCEEDED,
    SNSR_RC_REPEAT,
    SNSR_RC_SETTING_FAILED,
    SNSR_RC_SETTING_IS_READ_ONLY,
    SNSR_RC_SETTING_NOT_AVAILABLE,
    SNSR_RC_SETTING_NOT_FOUND,
    SNSR_RC_SKIP,
    SNSR_RC_SRC_CHANNEL_NOT_FOUND,
    SNSR_RC_SRC_ELEMENT_NOT_IN_BIN,
    SNSR_RC_SRC_PORT_IN_USE,
    SNSR_RC_STOP,
    SNSR_RC_STREAM,
    SNSR_RC_STREAM_END,
    SNSR_RC_UNKNOWN_OBJECT_TYPE,
    SNSR_RC_VALUE_NOT_SET,
    SNSR_RC_CODE_MODEL_TOO_OLD,
    SNSR_RC_RESERVED_B,
    SNSR_RC_NO_MODEL,
    SNSR_RC_REQUIRE_MISMATCH,
    SNSR_RC_VERSION_MISMATCH,
    SNSR_RC_LIBRARY_HEADER,
    SNSR_RC_LIBRARY_TOO_OLD,
    SNSR_RC_ALLOCATOR_EXISTS,
    SNSR_RC_NO_FUNC,
    SNSR_RC_NOT_SUPPORTED,
    SNSR_RC_TIMED_OUT
} SnsrRC;

typedef struct SnsrCallback_ *SnsrCallback;
typedef const struct SnsrCodeModel_ *SnsrCodeModel;
typedef void (*SnsrDataRelease)(const void *data);
typedef struct SnsrSession_ *SnsrSession;
typedef SnsrRC (*SnsrHandler)(SnsrSession s, const char *key, void *data);
typedef struct SnsrStream_  *SnsrStream;

SNSR_API SnsrCallback
snsrCallback(SnsrHandler h, SnsrDataRelease r, void *data);

SNSR_API void
snsrClearRC(SnsrSession s);

SNSR_API void
snsrDescribeError(SnsrSession s, const char *format, ...);

SNSR_API SnsrRC
snsrDup(SnsrSession s, SnsrSession *dst);

SNSR_API const char *
snsrErrorDetail(SnsrSession s);

SNSR_API SnsrRC
snsrForEach(SnsrSession s, const char *key, SnsrCallback c);

SNSR_API SnsrRC
snsrGetDouble(SnsrSession s, const char *key, double *value);

SNSR_API SnsrRC
snsrGetInt(SnsrSession s, const char *key, int *value);

SNSR_API SnsrRC
snsrGetStream(SnsrSession s, const char *key, SnsrStream *stream);

SNSR_API SnsrRC
snsrGetString(SnsrSession s, const char *key, const char **value);

SNSR_API SnsrRC
snsrLoad(SnsrSession s, SnsrStream inputStream);

#ifdef SNSR_USE_SUBSET
#  define snsrNew(s) snsrNewSubset((s), SNSR_VERSION)
#else
# ifdef SNSR_OMIT_OSS_COMPONENTS
#    define snsrNew(s) snsrNewOmitOSS((s), SNSR_VERSION)
#  else
#    define snsrNew(s) snsrNewIncludeOSS((s), SNSR_VERSION)
#  endif
#endif

SNSR_API SnsrRC
snsrNewSubset(SnsrSession *s, const char *version);

SNSR_API SnsrRC
snsrNewIncludeOSS(SnsrSession *s, const char *version);

SNSR_API SnsrRC
snsrNewOmitOSS(SnsrSession *s, const char *version);

SNSR_API SnsrRC
snsrProfile(SnsrSession s, SnsrStream out);

SNSR_API SnsrRC
snsrPush(SnsrSession s, const char *name, const void *data, size_t sizeInBytes);

SNSR_API SnsrRC
snsrRC(SnsrSession s);

SNSR_API const char *
snsrRCMessage(SnsrRC returnCode);

SNSR_API SnsrRC
snsrRequire(SnsrSession s, const char *key, const char *value);

SNSR_API SnsrRC
snsrReset(SnsrSession s);

SNSR_API SnsrRC
snsrRun(SnsrSession s);

SNSR_API SnsrRC
snsrSave(SnsrSession s, SnsrDataFormat format, SnsrStream outputStream);

SNSR_API SnsrRC
snsrSet(SnsrSession s, const char *keyValue);

SNSR_API SnsrRC
snsrSetDouble(SnsrSession s, const char *key, double value);

SNSR_API SnsrRC
snsrSetHandler(SnsrSession s, const char *key, SnsrCallback c);

SNSR_API SnsrRC
snsrSetInt(SnsrSession s, const char *key, int value);

SNSR_API SnsrRC
snsrSetStream(SnsrSession s, const char *key, SnsrStream stream);

SNSR_API SnsrRC
snsrSetString(SnsrSession s, const char *key, const char *value);

SNSR_API SnsrRC
snsrStop(SnsrSession s);


/* Input and output
 * https://doc.sensory.com/tnl/7.6/api/io/?key=@SDK_LICENSE_KEY@
 */

typedef enum {
    SNSR_ST_AF_DEFAULT,
    SNSR_ST_AF_DEFAULT_LOW_LATENCY,
    SNSR_ST_AF_LPCM_S16_16K,
    SNSR_ST_AF_LPCM_S16_16K_SAMPLES,
    SNSR_ST_AF_LPCM_S16_16K_LOW_LATENCY,
    SNSR_ST_AF_DEVICE,
    SNSR_ST_AF_DEVICE_LOW_LATENCY,
    SNSR_ST_AF_DEVICE_RATE_MODE,
    SNSR_ST_AF_DEVICE_RATE_MODE_LOW_LATENCY,
    SNSR_ST_AF_DEVID,
    SNSR_ST_AF_DEVID_LOW_LATENCY,
    SNSR_ST_AF_DEVID_RATE_MODE,
    SNSR_ST_AF_DEVID_RATE_MODE_LOW_LATENCY
} SnsrStreamAudioFormat;

typedef enum {
    SNSR_ST_MODE_READ,
    SNSR_ST_MODE_WRITE
} SnsrStreamMode;

typedef enum {
    SNSR_ST_META_BYTES_READ,
    SNSR_ST_META_BYTES_WRITTEN,
    SNSR_ST_META_IS_OPEN,
    SNSR_ST_META_IS_READABLE,
    SNSR_ST_META_IS_WRITABLE,
    SNSR_ST_META_OPEN_COUNT
} SnsrStreamMeta;

/* Input and output constructors
 * https://doc.sensory.com/tnl/7.6/api/io/?key=@SDK_LICENSE_KEY@#constructors
 */

#if defined(__ANDROID__) && !defined(NO_ASSET)
SNSR_API SnsrStream
snsrStreamFromAsset(AAssetManager *mgr, const char *filename);
#endif

SNSR_API SnsrStream
snsrStreamFromAudioDevice(SnsrStreamAudioFormat format, ...);

SNSR_API SnsrStream
snsrStreamFromAudioStream(SnsrStream a, SnsrStreamAudioFormat format, ...);

SNSR_API SnsrStream
snsrStreamFromBuffer(size_t initialSizeInBytes, size_t maxSizeInBytes);

SNSR_API SnsrStream
snsrStreamFromCode(SnsrCodeModel identifier);

SNSR_API SnsrStream
snsrStreamFromAudioFile(const char *filename, const char *mode,
                        SnsrStreamAudioFormat format, ...);

SNSR_API SnsrStream
snsrStreamFromFILE(FILE *handle, SnsrStreamMode mode);

SNSR_API SnsrStream
snsrStreamFromFileName(const char *filename, const char *mode);

SNSR_API SnsrStream
snsrStreamFromMemory(void *buffer, size_t bufferSize, SnsrStreamMode mode);

SNSR_API SnsrStream
snsrStreamFromOpenStream(SnsrStream source, size_t sizeInBytes);

#define snsrStreamFromProvider(p, d, r, w) snsrStream_alloc(p, d, r, w)

SNSR_API SnsrStream
snsrStreamFromStreams(SnsrStream a, SnsrStream b);

SNSR_API SnsrStream
snsrStreamFromString(const char *string);

typedef SnsrRC (*SnsrStreamEvent)(SnsrStream s, void *data);

SNSR_API SnsrStream
snsrStreamRaise(SnsrStreamEvent e, SnsrDataRelease r, void *data);

/* Input and output operations
 * https://doc.sensory.com/tnl/7.6/api/io/?key=@SDK_LICENSE_KEY@#operations
 */

SNSR_API int
snsrStreamAtEnd(SnsrStream b);

SNSR_API SnsrRC
snsrStreamClose(SnsrStream b);

SNSR_API size_t
snsrStreamCopy(SnsrStream dst, SnsrStream src, size_t sizeInBytes);

SNSR_API const char *
snsrStreamErrorDetail(SnsrStream b);

SNSR_API size_t
snsrStreamGetDelim(SnsrStream b, void *buffer, size_t bufferSize, int delim);

SNSR_API size_t
snsrStreamGetMeta(SnsrStream b, SnsrStreamMeta key);

SNSR_API SnsrRC
snsrStreamOpen(SnsrStream b);

SNSR_API size_t
snsrStreamPrint(SnsrStream b, const char *format, ...);

SNSR_API SnsrRC
snsrStreamRC(SnsrStream b);

SNSR_API size_t
snsrStreamRead(SnsrStream a, void *buffer, size_t size, size_t nitems);

SNSR_API size_t
snsrStreamSkip(SnsrStream a, size_t size, size_t nitems);

SNSR_API size_t
snsrStreamWrite(SnsrStream a, const void *buffer, size_t size, size_t nitems);

/* Input and output user-defined streams
 * https://doc.sensory.com/tnl/7.6/api/io/?key=@SDK_LICENSE_KEY@#user-defined
 */

typedef struct {
    const char *name;
    SnsrRC (*open)(SnsrStream b);
    SnsrRC (*close)(SnsrStream b);
    void   (*release)(SnsrStream b);
    size_t (*read)(SnsrStream b, void *data, size_t sizeInBytes);
    size_t (*write)(SnsrStream b, const void *data, size_t sizeInBytes);
} SnsrStream_Vmt;

SNSR_API SnsrStream
snsrStream_alloc(SnsrStream_Vmt *def, void *data, int readable, int writable);

SNSR_API void *
snsrStream_getData(SnsrStream b);

SNSR_API SnsrStream_Vmt *
snsrStream_getVmt(SnsrStream b);

SNSR_API void
snsrStream_setRC(SnsrStream h, SnsrRC code);

SNSR_API void
snsrStream_setDetail(SnsrStream b, const char *format, ...);


/* Memory management
 * https://doc.sensory.com/tnl/7.6/api/heap/?key=@SDK_LICENSE_KEY@
 */

SNSR_API void
snsrRelease(const void *handle);

SNSR_API void
snsrRetain(const void *handle);

SNSR_API void *
snsrMalloc(size_t size);

SNSR_API void
snsrFree(void *ptr);

SNSR_API void *
snsrRealloc(void *ptr, size_t size);

SNSR_API SnsrRC
snsrTearDown(void);


/* Library configuration
 * https://doc.sensory.com/tnl/7.6/api/library-config/?key=@SDK_LICENSE_KEY@#config-lib
 */

typedef enum {
    SNSR_CONFIG_ALLOC,
    SNSR_CONFIG_ALLOC_ADD_POOL,
    SNSR_CONFIG_PANIC_FUNC,
    SNSR_CONFIG_STT_SUPPORT,
    SNSR_CONFIG_THREAD_SUPPORT,
    SNSR_CONFIG_SECURITY_CHIP,
    SNSR_CONFIG_CLOCK_FUNC,
} SnsrConfig;

typedef uint32_t *(*SnsrChipComms)(uint32_t *in);
typedef uint64_t (*SnsrClock)(void);
typedef void (*SnsrPanic)(const char *format, va_list a);

SNSR_API SnsrRC
snsrConfig(SnsrConfig config, ...);


/* Heap allocators
 * https://doc.sensory.com/tnl/7.6/api/library-config/?key=@SDK_LICENSE_KEY@#heap-allocators
 */

typedef enum {
    SNSR_ALLOC_RC_OK,
    SNSR_ALLOC_RC_ERROR,
    SNSR_ALLOC_RC_ALLOCATOR_EXISTS,
    SNSR_ALLOC_RC_ALLOC_FAILED,
    SNSR_ALLOC_RC_NO_FUNC,
    SNSR_ALLOC_RC_NOT_SUPPORTED,
} SnsrAllocRC;

typedef struct {
    void  *(*malloc)(void *ctx, size_t size);
    void   (*free)(void *ctx, void *ptr);
    void  *(*realloc)(void *ctx, void *ptr, size_t size);
    size_t (*size)(void *ctx, void *ptr);
    size_t (*roundUp)(void *ctx, size_t size);
    size_t (*minPoolSize)(void *ctx, size_t maxAlloc, size_t maxCount);
    SnsrAllocRC (*addPool)(void *ctx, void *pool, size_t size);
    SnsrAllocRC (*setUp)(void *ctx);
    SnsrAllocRC (*tearDown)(void *ctx);
    void *ctx;
} SnsrAlloc_Vmt;

SNSR_API const SnsrAlloc_Vmt *
snsrAllocStdlib(void);

SNSR_API const SnsrAlloc_Vmt *
snsrAllocBuddy(void *poolStart, size_t poolSizeInBytes);

SNSR_API const SnsrAlloc_Vmt *
snsrAllocTLSF(void *poolStart, size_t poolSizeInBytes);

SNSR_API const SnsrAlloc_Vmt *
snsrAllocLock(const SnsrAlloc_Vmt *vmt);

SNSR_API const SnsrAlloc_Vmt *
snsrAllocPerf(const SnsrAlloc_Vmt *vmt);

SNSR_API size_t
snsrAllocPerfStats(SnsrStream out);



/* Compatibility, for convenience only.
 * These functions are not documented in the SDK API and are not
 * supported in any way.
 */
SNSR_API int
getopt(int argc, char *const argv[], const char *optstr);


/* Event setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/events/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_ADAPT_STARTED_EVENT "^adapt-started"
#define SNSR_ADAPTED_EVENT "^adapted"
#define SNSR_BEGIN_EVENT "^begin"
#define SNSR_DONE_EVENT "^done"
#define SNSR_END_EVENT "^end"
#define SNSR_ENROLLED_EVENT "^enrolled"
#define SNSR_FAIL_EVENT "^fail"
#define SNSR_LIMIT_EVENT "^limit"
#define SNSR_LISTEN_BEGIN_EVENT "^listen-begin"
#define SNSR_LISTEN_END_EVENT "^listen-end"
#define SNSR_NEW_USER_EVENT "^new-user"
#define SNSR_NEXT_EVENT "^next"
#define SNSR_NLU_INTENT_EVENT "^nlu-intent"
#define SNSR_NLU_SLOT_EVENT "^nlu-slot"
#define SNSR_PASS_EVENT "^pass"
#define SNSR_PAUSE_EVENT "^pause"
#define SNSR_PROG_EVENT "^progress"
#define SNSR_RESULT_EVENT "^result"
#define SNSR_PARTIAL_RESULT_EVENT "^result-partial"
#define SNSR_RESUME_EVENT "^resume"
#define SNSR_SAMPLES_EVENT "^sample-count"
#define SNSR_SILENCE_EVENT "^silence"
#define SNSR_SLM_RESULT_EVENT "^slm-result"
#define SNSR_SLM_PARTIAL_RESULT_EVENT "^slm-result-partial"
#define SNSR_SLM_START_EVENT "^slm-start"

/* Iterator setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/iterators/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_ENROLLMENT_LIST "enrollment-iterator"
#define SNSR_MODEL_LIST "model-iterator"
#define SNSR_NLU_ENTITY_LIST "nlu-entity-iterator"
#define SNSR_NLU_SLOT_LIST "nlu-slot-iterator"
#define SNSR_NLU_WORD_LIST "nlu-word-iterator"
#define SNSR_OPERATING_POINT_LIST "operating-point-iterator"
#define SNSR_PHONE_LIST "phone-iterator"
#define SNSR_PHRASE_LIST "phrase-iterator"
#define SNSR_REASON_LIST "reason-iterator"
#define SNSR_USER_LIST "user-iterator"
#define SNSR_VOCAB_LIST "vocab-iterator"
#define SNSR_WORD_LIST "word-iterator"

/* Result setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/results/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_AUDIO_STREAM "audio-stream"
#define SNSR_AUDIO_STREAM_FIRST "audio-stream-first"
#define SNSR_AUDIO_STREAM_LAST "audio-stream-last"
#define SNSR_RES_AVAILABLE_POINT "available-point"
#define SNSR_RES_BEGIN_MS "begin-ms"
#define SNSR_RES_BEGIN_SAMPLE "begin-sample"
#define SNSR_RES_CONF_SCORE "confidence-score"
#define SNSR_RES_DOMAIN "domain"
#define SNSR_RES_EMBEDDED_MODEL_PRODUCTION_READY "dsp.production-ready"
#define SNSR_RES_MIN_EMBEDDED_VERSION "dsp.t-slice-version"
#define SNSR_RES_END_MS "end-ms"
#define SNSR_RES_END_SAMPLE "end-sample"
#define SNSR_RES_ENROLLMENT_COUNT "enrollment-count"
#define SNSR_RES_ENROLLMENT_ID "enrollment-id"
#define SNSR_RES_FRAMES "frame-count"
#define SNSR_RES_ID "id"
#define SNSR_MODEL_STREAM "model-stream"
#define SNSR_RES_NLU_ENTITY_COUNT "nlu-entity-count"
#define SNSR_RES_NLU_ENTITY_NAME "nlu-entity-name"
#define SNSR_RES_NLU_ENTITY_SCORE "nlu-entity-score."
#define SNSR_RES_NLU_ENTITY_VALUE "nlu-entity-value."
#define SNSR_RES_NLU_INTENT_NAME "nlu-intent-name"
#define SNSR_RES_NLU_INTENT_SCORE "nlu-intent-score"
#define SNSR_RES_NLU_INTENT_VALUE "nlu-intent-value"
#define SNSR_RES_NLU_COUNT "nlu-match-count"
#define SNSR_RES_NLU_INDEX "nlu-match-index"
#define SNSR_RES_NLU_SLOT_COUNT "nlu-slot-count"
#define SNSR_RES_NLU_SLOT_NAME "nlu-slot-name"
#define SNSR_RES_NLU_SLOT_SCORE "nlu-slot-score."
#define SNSR_RES_NLU_SLOT_VALUE "nlu-slot-value."
#define SNSR_RES_NOISE_ENERGY "noise-energy"
#define SNSR_RES_PERCENT_DONE "percent-done"
#define SNSR_RES_CPU_SECONDS_USED "profile:real-time"
#define SNSR_RES_REASON "reason"
#define SNSR_RES_GUIDANCE "reason-guidance"
#define SNSR_RES_REASON_PASS "reason-pass"
#define SNSR_RES_REASON_THRESHOLD "reason-threshold"
#define SNSR_RES_REASON_VALUE "reason-value"
#define SNSR_RES_COUNT "result-count"
#define SNSR_RES_INDEX "result-index"
#define SNSR_RES_SAMPLES "sample-count"
#define SNSR_RES_SCORE "score"
#define SNSR_RES_SIGNAL_ENERGY "signal-energy"
#define SNSR_RES_SNR "snr"
#define SNSR_RES_SV_SCORE "sv-score"
#define SNSR_RES_TEXT "text"
#define SNSR_RES_USER_COUNT "user-count"
#define SNSR_RES_USER_INDEX "user-index"

/* Runtime setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/runtime/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_SOURCE_AUDIO_PCM "->audio-pcm"
#define SNSR_SOURCE_FEATURE "->feature"
#define SNSR_SINK_AUDIO_PCM "<-audio-pcm"
#define SNSR_SINK_FEATURE "<-feature"
#define SNSR_ADD_CONTEXT "add-context"
#define SNSR_AUDIO_STREAM_FROM "audio-stream-from"
#define SNSR_AUDIO_STREAM_TO "audio-stream-to"
#define SNSR_AUTO_FLUSH "auto-flush"
#define SNSR_DELETE_USER "delete-user"
#define SNSR_EMBEDDED_ACMODEL_STREAM "dsp-acmodel-stream"
#define SNSR_EMBEDDED_HEADER_STREAM "dsp-header-stream"
#define SNSR_EMBEDDED_SEARCH_STREAM "dsp-search-stream"
#define SNSR_EMBEDDED_TARGET "dsp-target"
#define SNSR_GRAMMAR_STREAM "grammar-stream."
#define SNSR_MODEL_LICENSE_EXPDATE "model-license-exp-date"
#define SNSR_MODEL_LICENSE_EXPIRES "model-license-exp-message"
#define SNSR_MODEL_LICENSE_WARNING "model-license-exp-warn"
#define SNSR_MODEL_NAME "model-name"
#define SNSR_PREPARE_SUBSET_INIT "model:ids"
#define SNSR_NLU_GRAMMAR_STREAM "nlu-grammar-stream."
#define SNSR_PHRASES_STREAM "phrases-stream."
#define SNSR_PRUNE_SETTINGS "prune:enable"
#define SNSR_RE_ADAPT "re-adapt"
#define SNSR_RENAME_USER "rename-user"
#define SNSR_SKIP_TO_MS "skip-to-ms"
#define SNSR_SKIP_TO_SAMPLE "skip-to-sample"
#define SNSR_TAG_IDENTIFIER "tag-identifier"

/* Configuration setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/configuration/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_SLOT_0 "0."
#define SNSR_SLOT_1 "1."
#define SNSR_AC_PRUNE_TOP_K "ac-prune-top-k"
#define SNSR_ACCURACY "accuracy"
#define SNSR_RES_AM_SIZE "am-size"
#define SNSR_AUDIO_STREAM_SIZE "audio-stream-size"
#define SNSR_BACKOFF "backoff"
#define SNSR_CACHE_FILE "cache-file"
#define SNSR_COMPLETE_ONLY "complete-only"
#define SNSR_ENROLLMENT_CONTEXT "ctx-enroll"
#define SNSR_CUSTOM_VOCAB "custom-vocab"
#define SNSR_DEBUG_LOG_FILE "debug-log-file"
#define SNSR_SPOT_DELAY "delay"
#define SNSR_DURATION_MS "duration-ms"
#define SNSR_ENROLLMENT_TASK_INDEX "enrollment-task-index"
#define SNSR_FEATURE_HASH "fex-hash"
#define SNSR_HOLD_OVER "hold-over"
#define SNSR_INCLUDE_LEADING_SILENCE "include-leading-silence"
#define SNSR_INCLUDE_MODEL "include-model"
#define SNSR_INCLUDE_WAKE_WORD_AUDIO "include-wake-word-audio"
#define SNSR_INTERACTIVE_MODE "interactive"
#define SNSR_LEADING_SILENCE "leading-silence"
#define SNSR_LISTEN_WINDOW "listen-window"
#define SNSR_RES_LM_SIZE "lm-size"
#define SNSR_LOOP "loop"
#define SNSR_LOW_FR_OPERATING_POINT "low-fr-operating-point"
#define SNSR_MAX_RECORDING "max-recording"
#define SNSR_MAX_USERS "max-users"
#define SNSR_NLU_RES_MAX "nlu-match-max"
#define SNSR_RES_NLU_SIZE "nlu-size"
#define SNSR_OPERATING_POINT "operating-point"
#define SNSR_PARTIAL_RESULT_INTERVAL "partial-result-interval"
#define SNSR_PASS_THROUGH "pass-through"
#define SNSR_RES_PUSH_BUFFER_BACKLOG "push-buffer-backlog"
#define SNSR_PUSH_BUFFER_SIZE "push-buffer-size"
#define SNSR_PUSH_DURATION_LIMIT "push-duration-limit"
#define SNSR_RAM_LIMIT "ram-limit"
#define SNSR_ENROLLMENT_TARGET "req-enroll"
#define SNSR_RESULT_MAX "result-max"
#define SNSR_SAMPLE_RATE "samples-per-second"
#define SNSR_SAVE_ENROLLMENT_AUDIO "save-enroll-audio"
#define SNSR_SCORE_OFFSET "score-offset"
#define SNSR_OOV_REJECT "search.frame-nota"
#define SNSR_SHOW_SILENCE "show-silence"
#define SNSR_SLM_ENABLED "slm-enabled"
#define SNSR_RES_SLM_SIZE "slm-size"
#define SNSR_SLM_TURN_LIMIT "slm-turn-limit"
#define SNSR_SLOT "slot"
#define SNSR_STT_PROFILE "stt-profile"
#define SNSR_SV_THRESHOLD "sv-threshold"
#define SNSR_TASK_NAME "task-name"
#define SNSR_TASK_TYPE "task-type"
#define SNSR_TASK_TYPE_AND_VERSION_LIST "task-type-and-version-list"
#define SNSR_TASK_VERSION "task-version"
#define SNSR_THRESHOLD "threshold"
#define SNSR_TRAILING_SILENCE "trailing-silence"
#define SNSR_USER "user"

/* Value setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/values/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_ENROLL "enroll"
#define SNSR_FEATURE "feature"
#define SNSR_FEATURE_LVCSR "feature-lvcsr"
#define SNSR_FEATURE_PHRASESPOT "feature-phrasespot"
#define SNSR_FEATURE_VAD "feature-vad"
#define SNSR_LVCSR "lvcsr"
#define SNSR_PHRASESPOT "phrasespot"
#define SNSR_PHRASESPOT_VAD "phrasespot-vad"
#define SNSR_VAD "vad"

/* Library information setting keys
 * https://doc.sensory.com/tnl/7.6/api/setting-keys/library-information/?key=@SDK_LICENSE_KEY@
 */
#define SNSR_ACCELERATION "accel-info"
#define SNSR_LIBRARY_INFO "library-info"
#define SNSR_LICENSE_EXPDATE "license-exp-date"
#define SNSR_LICENSE_EXPIRES "license-exp-message"
#define SNSR_LICENSE_WARNING "license-exp-warn"
#define SNSR_OSS_COMPONENTS "oss-components"
#define SNSR_STT_SUPPORT "stt-support"
#define SNSR_THREAD_SUPPORT "thread-support"


#if defined(__cplusplus)
}
#endif
#endif
