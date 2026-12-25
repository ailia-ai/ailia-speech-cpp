/**
 * \~japanese
 * @file ailia_speech.h
 * @brief ailia Speech AI音声認識 ライブラリ
 * @copyright AXELL CORPORATION, ailia Inc.
 * @date 2026/10/30
 */

#ifndef INCLUDED_AILIA_SPEECH
#define INCLUDED_AILIA_SPEECH

/* エラーコードと構造体 */

#include "ailia.h"
#include "ailia_tokenizer.h"

/* 呼び出し規約 */

#if defined(_WIN64) || defined(_M_X64) || defined(__amd64__) || defined(__x86_64__) || defined(__APPLE__) || \
    defined(__ANDROID__) || defined(ANDROID) || defined(__linux__) || defined(NN_NINTENDO_SDK)
#define AILIA_API
#else
#define AILIA_API __stdcall
#endif

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************
 * モデルタイプ定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_TINY
 * @brief Whisper Tiny model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_TINY
 * @brief Whisper Tiny model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_TINY (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_BASE
 * @brief Whisper Base model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_BASE
 * @brief Whisper Base model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_BASE (1)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_SMALL
 * @brief Whisper Small model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_SMALL
 * @brief Whisper Small model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_SMALL (2)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_MEDIUM
 * @brief Whisper Medium model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_MEDIUM
 * @brief Whisper Medium model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_MEDIUM (3)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE
 * @brief Whisper Large model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE
 * @brief Whisper Large model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE (4)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3
 * @brief Whisper Large V3 model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3
 * @brief Whisper Large V3 model
 */
#define AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3 (5)

/**
 * \~japanese
 * @def AILIA_SPEECH_MODEL_TYPE_SENSEVOICE_SMALL
 * @brief SenseVoice Small model
 *
 * \~english
 * @def AILIA_SPEECH_MODEL_TYPE_SENSEVOICE_SMALL
 * @brief SenseVoice Small model
 */
#define AILIA_SPEECH_MODEL_TYPE_SENSEVOICE_SMALL (10)

/****************************************************************
 * 量子化モード定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_QUANTIZATION_NONE
 * @brief 量子化を行いません（既定値）。
 * \~english
 * @def AILIA_SPEECH_QUANTIZATION_NONE
 * @brief Disable quantization (default).
 */
#define AILIA_SPEECH_QUANTIZATION_NONE (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_QUANTIZATION_INT8
 * @brief 対応する演算に INT8 量子化を使用します。
 * \~english
 * @def AILIA_SPEECH_QUANTIZATION_INT8
 * @brief Use INT8 quantization for supported operations.
 */
#define AILIA_SPEECH_QUANTIZATION_INT8 (1)

/****************************************************************
 * タスク定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_TASK_TRANSCRIBE
 * @brief 音声のテキスト化を行います
 *
 * \~english
 * @def AILIA_SPEECH_TASK_TRANSCRIBE
 * @brief Transcribe mode
 */
#define AILIA_SPEECH_TASK_TRANSCRIBE (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_TASK_TRANSLATE
 * @brief 音声のテキスト化と翻訳を行います
 *
 * \~english
 * @def AILIA_SPEECH_TASK_TRANSLATE
 * @brief Translate mode
 */
#define AILIA_SPEECH_TASK_TRANSLATE (1)

/****************************************************************
 * 制約定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_CONSTRAINT_CHARACTERS
 * @brief 文字の制約を行います。
 *
 * \~english
 * @def AILIA_SPEECH_CONSTRAINT_CHARACTERS
 * @brief Constraint by characters
 */
#define AILIA_SPEECH_CONSTRAINT_CHARACTERS (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_CONSTRAINT_WORDS
 * @brief 単語の制約を行います。単語はカンマで区切ります。
 *
 * \~english
 * @def AILIA_SPEECH_CONSTRAINT_WORDS
 * @brief Constraint by words. Separate words with commas.
 */
#define AILIA_SPEECH_CONSTRAINT_WORDS (1)

/****************************************************************
 * フラグ定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_FLAG_NONE
 * @brief フラグを設定しません
 *
 * \~english
 * @def AILIA_SPEECH_FLAG_NONE
 * @brief Default flag
 */
#define AILIA_SPEECH_FLAG_NONE (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_FLAG_LIVE
 * @brief ライブ変換モードを有効にします
 * @details 話者分離を併用すると、話者が未確定の発話とそれに続く発話は中間結果に残ります。
 *          話者が判明した時点、発話終了から30秒分の音声を入力した時点、入力終了時の
 *          いずれか早い時点で、発話順に確定します。
 *
 * \~english
 * @def AILIA_SPEECH_FLAG_LIVE
 * @brief Enable live transcribe mode
 * @details With speaker diarization, speech with an unknown speaker and subsequent text
 *          remain in the intermediate callback. Results are published in order when the
 *          speaker is identified, after 30 seconds of additional audio, or at end of input.
 */
#define AILIA_SPEECH_FLAG_LIVE (1)

/****************************************************************
 * VAD定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_VAD_TYPE_SILERO
 * @brief SileroVAD
 *
 * \~english
 * @def AILIA_SPEECH_VAD_TYPE_SILERO
 * @brief SileroVAD
 */
#define AILIA_SPEECH_VAD_TYPE_SILERO (0)

/****************************************************************
 * DIARIZATION定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @brief PyannoteAudio
 *
 * \~english
 * @def AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @brief PyannoteAudio
 */
#define AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO (0)

/****************************************************************
 * 辞書定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_DICTIONARY_TYPE_REPLACE
 * @brief 置換辞書
 *
 * \~english
 * @def AILIA_SPEECH_DICTIONARY_TYPE_REPLACE
 * @brief Dictionary for replace
 */
#define AILIA_SPEECH_DICTIONARY_TYPE_REPLACE (0)

/****************************************************************
 * 後処理定義
 **/

/**
 * \~japanese
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_T5
 * @brief T5
 *
 * \~english
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_T5
 * @brief T5
 */
#define AILIA_SPEECH_POST_PROCESS_TYPE_T5 (0)

/**
 * \~japanese
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_EN_JA
 * @brief FuguMT EN JA
 * @details
 * 最大トークン長は384です。これを超えた場合はStripされます。
 *
 * \~english
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_EN_JA
 * @brief FuguMT EN JA
 * @details
 * The maximum token length is 384. If exceeded, it will be stripped.
 */
#define AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_EN_JA (1)

/**
 * \~japanese
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_JA_EN
 * @brief FuguMT JA EN
 * @details
 * 最大トークン長は512です。これを超えた場合はStripされます。
 *
 * \~english
 * @def AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_EN_JA
 * @brief FuguMT JA EN
 * @details
 * The maximum token length is 512. If exceeded, it will be stripped.
 */
#define AILIA_SPEECH_POST_PROCESS_TYPE_FUGUMT_JA_EN (2)

/****************************************************************
 * APIコールバック定義
 **/

// 接続が必要なAPI

#if defined(_WIN32) && !defined(_WIN64)
#define AILIA_SPEECH_USER_API __stdcall
#else
#define AILIA_SPEECH_USER_API
#endif

// ailia.audio API
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_FRAME_LEN)(int*, int, int, int, int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_MEL_SPECTROGRAM)(void*, const void*, int, int, int, int, int, int, int, int, float, int, float, float, int, int, int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_AUDIO_RESAMPLE)(void*, const void*, int, int, int, int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_RESAMPLE_LEN)(int*, int, int, int);

// ailia.tokenizer API
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_CREATE)(struct AILIATokenizer**, int, int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_OPEN_MODEL_FILE_A)(struct AILIATokenizer*, const char*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_OPEN_MODEL_FILE_W)(struct AILIATokenizer*, const wchar_t*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_ENCODE)(struct AILIATokenizer*, const char*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TOKEN_COUNT)(struct AILIATokenizer*, unsigned int*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TOKENS)(struct AILIATokenizer*, int*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_DECODE)(struct AILIATokenizer*, const int*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TEXT_LENGTH)(struct AILIATokenizer*, unsigned int*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TEXT)(struct AILIATokenizer*, char*, unsigned int);
typedef void(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_DESTROY)(struct AILIATokenizer*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_UTF8_TO_UTF32)(unsigned int*, unsigned int*, const char*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_TOKENIZER_UTF32_TO_UTF8)(char*, unsigned int*, unsigned int);

// ailia API
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_CREATE)(struct AILIANetwork**, int, int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_FILE_A)(struct AILIANetwork*, const char*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_FILE_W)(struct AILIANetwork*, const wchar_t*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_MEM)(struct AILIANetwork*, const void*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_SET_MEMORY_MODE)(struct AILIANetwork*, unsigned int);
typedef void(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_DESTROY)(struct AILIANetwork*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_UPDATE)(struct AILIANetwork*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_BLOB_INDEX_BY_INPUT_INDEX)(struct AILIANetwork*, unsigned int*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_BLOB_INDEX_BY_OUTPUT_INDEX)(struct AILIANetwork*, unsigned int*, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_BLOB_DATA)(struct AILIANetwork*, void*, unsigned int, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_SET_INPUT_BLOB_DATA)(struct AILIANetwork*, const void*, unsigned int, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_SET_INPUT_BLOB_SHAPE)(struct AILIANetwork*, const AILIAShape*, unsigned int, unsigned int);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_BLOB_SHAPE)(struct AILIANetwork*, AILIAShape*, unsigned int, unsigned int);
typedef const char*(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_ERROR_DETAIL)(struct AILIANetwork*);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_COPY_BLOB_DATA)(struct AILIANetwork* dst_net, unsigned int dst_blob_idx, struct AILIANetwork* src_net, unsigned int src_blob_idx);
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_AILIA_GET_ENVIRONMENT)(AILIAEnvironment** env, unsigned int env_idx, unsigned int version);

/**
 * \~japanese
 * @def AILIA_SPEECH_API_CALLBACK_VERSION
 * @brief 構造体バージョン
 *
 * \~english
 * @def AILIA_SPEECH_API_CALLBACK_VERSION
 * @brief Struct version
 */
#define AILIA_SPEECH_API_CALLBACK_VERSION (6)

/* APIコールバック関数構造体 */
typedef struct _AILIASpeechApiCallback {
	AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_FRAME_LEN ailiaAudioGetFrameLen;
	AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_MEL_SPECTROGRAM ailiaAudioGetMelSpectrogram;
	AILIA_SPEECH_USER_API_AILIA_AUDIO_RESAMPLE ailiaAudioResample;
	AILIA_SPEECH_USER_API_AILIA_AUDIO_GET_RESAMPLE_LEN ailiaAudioGetResampleLen;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_CREATE ailiaTokenizerCreate;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_OPEN_MODEL_FILE_A ailiaTokenizerOpenModelFileA;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_OPEN_MODEL_FILE_W ailiaTokenizerOpenModelFileW;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_ENCODE ailiaTokenizerEncode;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TOKEN_COUNT ailiaTokenizerGetTokenCount;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TOKENS ailiaTokenizerGetTokens;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_DECODE ailiaTokenizerDecode;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TEXT_LENGTH ailiaTokenizerGetTextLength;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_GET_TEXT ailiaTokenizerGetText;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_DESTROY ailiaTokenizerDestroy;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_UTF8_TO_UTF32 ailiaTokenizerUtf8ToUtf32;
	AILIA_SPEECH_USER_API_AILIA_TOKENIZER_UTF32_TO_UTF8 ailiaTokenizerUtf32ToUtf8;
	AILIA_SPEECH_USER_API_AILIA_CREATE ailiaCreate;
	AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_FILE_A ailiaOpenWeightFileA;
	AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_FILE_W ailiaOpenWeightFileW;
	AILIA_SPEECH_USER_API_AILIA_OPEN_WEIGHT_MEM ailiaOpenWeightMem;
	AILIA_SPEECH_USER_API_AILIA_SET_MEMORY_MODE ailiaSetMemoryMode;
	AILIA_SPEECH_USER_API_AILIA_DESTROY ailiaDestroy;
	AILIA_SPEECH_USER_API_AILIA_UPDATE ailiaUpdate;
	AILIA_SPEECH_USER_API_AILIA_GET_BLOB_INDEX_BY_INPUT_INDEX ailiaGetBlobIndexByInputIndex;
	AILIA_SPEECH_USER_API_AILIA_GET_BLOB_INDEX_BY_OUTPUT_INDEX ailiaGetBlobIndexByOutputIndex;
	AILIA_SPEECH_USER_API_AILIA_GET_BLOB_DATA ailiaGetBlobData;
	AILIA_SPEECH_USER_API_AILIA_SET_INPUT_BLOB_DATA ailiaSetInputBlobData;
	AILIA_SPEECH_USER_API_AILIA_SET_INPUT_BLOB_SHAPE ailiaSetInputBlobShape;
	AILIA_SPEECH_USER_API_AILIA_GET_BLOB_SHAPE ailiaGetBlobShape;
	AILIA_SPEECH_USER_API_AILIA_GET_ERROR_DETAIL ailiaGetErrorDetail;
	AILIA_SPEECH_USER_API_AILIA_COPY_BLOB_DATA ailiaCopyBlobData;
	AILIA_SPEECH_USER_API_AILIA_GET_ENVIRONMENT ailiaGetEnvironment;
} AILIASpeechApiCallback;

/****************************************************************
 * 中間情報取得コールバック
 **/

/**
 * \~japanese
 * @brief 推論の途中の状況を通知します。
 * @param handle ailiaSpeechSetIntermediateCallbackに指定したhandle
 * @param text   推論の途中のテキスト
 * @return
 *   0を返すと継続、0以外を返すと推論を中断します。
 *
 * \~english
 * @brief Notify the status during the inference.
 * @param handle handle specified in ailiaSpeechSetIntermediateCallback
 * @param text   text in the middle of reasoning
 * @return
 *   Return 0 to continue, non-zero to abort inference.
 */
typedef int(AILIA_SPEECH_USER_API* AILIA_SPEECH_USER_API_INTERMEDIATE_CALLBACK)(void* handle, const char* text);

/****************************************************************
 * ネットワークオブジェクトのインスタンス
 **/

struct AILIASpeech;

/**
 * \~japanese
 * @def AILIA_SPEECH_TEXT_VERSION
 * @brief 構造体バージョン
 *
 * \~english
 * @def AILIA_SPEECH_TEXT_VERSION
 * @brief Struct version
 */
#define AILIA_SPEECH_TEXT_VERSION (2)

/**
 * \~japanese
 * @def AILIA_SPEECH_SPEAKER_ID_UNKNOWN
 * @brief speaker_id が無効であることを示す値 (話者分離無効時などに設定される)
 * @details 話者分離が有効な場合、確定時に話者を特定できない発話には、直前の話者IDを
 *          使用します。直前の結果がない場合は 0 を使用します。
 *
 * \~english
 * @def AILIA_SPEECH_SPEAKER_ID_UNKNOWN
 * @brief Indicates an invalid speaker_id, for example when speaker diarization is disabled.
 * @details With speaker diarization enabled, a result with no matching speaker uses the
 *          preceding result's speaker ID, or 0 if there is no preceding result.
 */
#define AILIA_SPEECH_SPEAKER_ID_UNKNOWN 0xFFFFFFFF

typedef struct _AILIASpeechText {
	const char* text;
	float time_stamp_begin;
	float time_stamp_end;
	unsigned int speaker_id;
	const char* language;
	float confidence;
} AILIASpeechText;

/****************************************************************
 * Speech2Text API
 **/

/**
 * \~japanese
 * @brief ネットワークオブジェクトを作成します。
 * @param net ネットワークオブジェクトポインタへのポインタ
 * @param env_id 計算に利用する推論実行環境のID( ailiaGetEnvironment() で取得)  \ref AILIA_ENVIRONMENT_ID_AUTO にした場合は自動で選択する
 * @param num_thread スレッド数の上限(  \ref AILIA_MULTITHREAD_AUTO  にした場合は自動で設定)
 * @param memory_mode メモリモード(AILIA_MEMORY_MODE_*)
 * @param task AILIA_SPEECH_TASK_*
 * @param flag AILIA_SPEECH_FLAG_*の論理和
 * @param api_callback ailiaのAPIへのコールバック
 * @param version AILIA_SPEECH_API_CALLBACK_VERSION
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   ネットワークオブジェクトを作成します。
 *
 * \~english
 * @brief Creates a network instance.
 * @param net A pointer to the network instance pointer
 * @param env_id The ID of the inference backend used for computation (obtained by  ailiaGetEnvironment() ). It is selected automatically if  \ref AILIA_ENVIRONMENT_ID_AUTO  is specified.
 * @param num_thread The upper limit on the number of threads (It is set automatically if  \ref AILIA_MULTITHREAD_AUTO
 * @param memory_mode The memory mode (AILIA_MEMORY_MODE_*)
 * @param task AILIA_SPEECH_TASK_*
 * @param flag OR of AILIA_SPEECH_FLAG_*
 * @param api_callback The callback for ailia API
 * @param version AILIA_SPEECH_API_CALLBACK_VERSION
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Creates a network instance.
 */
int AILIA_API ailiaSpeechCreate(struct AILIASpeech** net, int env_id, int num_thread, int memory_mode, int task, int flags, AILIASpeechApiCallback callback, int version);

/**
 * \~japanese
 * @brief Whisper と SenseVoice Small の ONNX モデルの量子化モードを設定します。
 * @param net インスタンス
 * @param mode AILIA_SPEECH_QUANTIZATION_NONE（既定値）または AILIA_SPEECH_QUANTIZATION_INT8
 * @return 成功時は AILIA_STATUS_SUCCESS。INT8 を利用できない環境では AILIA_STATUS_UNIMPLEMENTED。
 * @details
 *   ailiaSpeechCreate の後、モデルを開く前に呼び出します。INT8 では AILIA_ENVIRONMENT_ID_AUTO で
 *   利用可能なアクセラレータと CPU を併用し、CPU 環境を指定した場合は CPU のみを使用します。
 *
 * \~english
 * @brief Set the quantization mode for Whisper and SenseVoice Small ONNX models.
 * @param net Instance
 * @param mode AILIA_SPEECH_QUANTIZATION_NONE (default) or AILIA_SPEECH_QUANTIZATION_INT8
 * @return AILIA_STATUS_SUCCESS on success or AILIA_STATUS_UNIMPLEMENTED if INT8 is unavailable.
 * @details
 *   Call after ailiaSpeechCreate and before opening a model. With INT8, AILIA_ENVIRONMENT_ID_AUTO
 *   uses available accelerators alongside the CPU. Selecting the CPU environment disables acceleration.
 */
int AILIA_API ailiaSpeechSetQuantizationMode(struct AILIASpeech* net, int mode);

/**
 * \~japanese
 * @brief モデルを指定します。(MBSC)
 * @param net ネットワークオブジェクトポインタ
 * @param encoder_path onnxファイルのパス名(MBSC)
 * @param decoder_path onnxファイルのパス名(MBSC)
 * @param model_type AILIA_SPEECH_MODEL_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   Qualcomm NPU（QNN）で実行する場合は、encoder_pathとdecoder_pathの両方に同じ.qnnパッケージを指定します。
 *   MediaTek Neuron Adapterで実行する場合は、両方に同じ.neuronパッケージを指定し、model_typeにはパッケージと一致するモデルタイプを指定します（Large V3 Turboは \ref AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3 ）。
 *
 * \~english
 * @brief Set models into a network instance.
 * @param net A network instance pointer
 * @param encoder_path The path name to the onnx file (MBSC)
 * @param decoder_path The path name to the onnx file (MBSC)
 * @param model_type AILIA_SPEECH_MODEL_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   To run on the Qualcomm NPU (QNN), pass the same .qnn package as both encoder_path and decoder_path.
 *   For MediaTek Neuron Adapter, pass the same .neuron package as both paths and set model_type to the model type of the package (\ref AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3 for Large V3 Turbo).
 */
int AILIA_API ailiaSpeechOpenModelFileA(struct AILIASpeech* net, const char* encoder_path, const char* decoder_path, int model_type);

/**
 * \~japanese
 * @brief モデルを指定します。(UTF16)
 * @param net ネットワークオブジェクトポインタ
 * @param encoder_path onnxファイルのパス名(UTF16)
 * @param decoder_path onnxファイルのパス名(UTF16)
 * @param model_type AILIA_SPEECH_MODEL_TYPE_*
 * @param task AILIA_SPEECH_TASK_*
 * @param flag AILIA_SPEECH_FLAG_*の論理和
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   Qualcomm NPU（QNN）で実行する場合は、encoder_pathとdecoder_pathの両方に同じ.qnnパッケージを指定します。
 *   MediaTek Neuron Adapterで実行する場合は、両方に同じ.neuronパッケージを指定し、model_typeにはパッケージと一致するモデルタイプを指定します（Large V3 Turboは \ref AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3 ）。
 *
 * \~english
 * @brief Set models into a network instance.
 * @param net A network instance pointer
 * @param encoder_path The path name to the onnx file (UTF16)
 * @param decoder_path The path name to the onnx file (UTF16)
 * @param model_type AILIA_SPEECH_MODEL_TYPE_*
 * @param task AILIA_SPEECH_TASK_*
 * @param flag OR of AILIA_SPEECH_FLAG_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   To run on the Qualcomm NPU (QNN), pass the same .qnn package as both encoder_path and decoder_path.
 *   For MediaTek Neuron Adapter, pass the same .neuron package as both paths and set model_type to the model type of the package (\ref AILIA_SPEECH_MODEL_TYPE_WHISPER_MULTILINGUAL_LARGE_V3 for Large V3 Turbo).
 */
int AILIA_API ailiaSpeechOpenModelFileW(struct AILIASpeech* net, const wchar_t* encoder_path, const wchar_t* decoder_path, int model_type);

/**
 * \~japanese
 * @brief 無音検知に適用するVADモデルを指定します。(MBSC)
 * @param net ネットワークオブジェクトポインタ
 * @param vad_path onnxファイルのパス名(MBSC)
 * @param vad_type AILIA_SPEECH_VAD_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   VADを有効にするにはailiaSpeechSetSilentThresholdで判定しきい値を設定する必要があります。
 *
 * \~english
 * @brief Set vad model for voice activity detection.
 * @param net A network instance pointer
 * @param vad_path The path name to the onnx file (MBSC)
 * @param vad_type AILIA_SPEECH_VAD_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   To enable VAD, you need to set the detection threshold using ailiaSpeechSetSilentThreshold.
 */
int AILIA_API ailiaSpeechOpenVadFileA(struct AILIASpeech* net, const char* vad_path, int vad_type);

/**
 * \~japanese
 * @brief 無音検知に適用するVADモデルを指定します。(UTF16)
 * @param net ネットワークオブジェクトポインタ
 * @param vad_path onnxファイルのパス名(UTF16)
 * @param vad_type AILIA_SPEECH_VAD_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   VADを有効にするにはailiaSpeechSetSilentThresholdで判定しきい値を設定する必要があります。
 *
 * \~english
 * @brief Set vad model for voice activity detection.
 * @param net A network instance pointer
 * @param vad_path The path name to the onnx file (UTF16)
 * @param vad_type AILIA_SPEECH_VAD_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   To enable VAD, you need to set the detection threshold using ailiaSpeechSetSilentThreshold.
 */
int AILIA_API ailiaSpeechOpenVadFileW(struct AILIASpeech* net, const wchar_t* vad_path, int vad_type);

/**
 * \~japanese
 * @brief 誤り訂正辞書を指定します。(MBSC)
 * @param net ネットワークオブジェクトポインタ
 * @param dictionary_path 辞書ファイルのパス名(MBSC)
 * @param dictionary_type AILIA_SPEECH_DICTIONARY_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set dictionary for error correction.
 * @param net A network instance pointer
 * @param dictionary_path The path name to the dictionary file (MBSC)
 * @param dictionary_type AILIA_SPEECH_DICTIONARY_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenDictionaryFileA(struct AILIASpeech* net, const char* dictionary_path, int dictionary_type);

/**
 * \~japanese
 * @brief 誤り訂正辞書を指定します。(UTF16)
 * @param net ネットワークオブジェクトポインタ
 * @param dictionary_path 辞書ファイルのパス名(UTF16)
 * @param dictionary_type AILIA_SPEECH_DICTIONARY_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set dictionary for error correction.
 * @param net A network instance pointer
 * @param dictionary_path The path name to the dictionary file (UTF16)
 * @param dictionary_type AILIA_SPEECH_DICTIONARY_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenDictionaryFileW(struct AILIASpeech* net, const wchar_t* dictionary_path, int dictionary_type);

/**
 * \~japanese
 * @brief 後処理に適用するAIモデルを指定します。(MBSC)
 * @param net ネットワークオブジェクトポインタ
 * @param encoder_path onnxファイルのパス名(MBSC)
 * @param decoder_path onnxファイルのパス名(MBSC)
 * @param source_path Tokenizerのmodelファイルのパス名(MBSC)
 * @param target_path Tokenizerのmodelファイルのパス名(MBSC)
 * @param prefix      T5のprefix (UTF8)、FuguMTの場合はNULL
 * @param post_process_type AILIA_SPEECH_POST_PROCESS_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set AI model for post process (MBSC)
 * @param net A network instance pointer
 * @param encoder_path The path name to the onnx file (MBSC)
 * @param decoder_path The path name to the onnx file (MBSC)
 * @param source_path The path name to the tokenizer model file (MBSC)
 * @param target_path The path name to the tokenizer model file (MBSC)
 * @param prefix      The prefix of T5 (UTF8), NULL for FuguMT
 * @param post_process_type AILIA_SPEECH_POST_PROCESS_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenPostProcessFileA(struct AILIASpeech* net, const char* encoder_path, const char* decoder_path, const char* source_path, const char* target_path, const char* prefix, int post_process_type);

/**
 * \~japanese
 * @brief 後処理に適用するAIモデルを指定します。(UTF16)
 * @param net ネットワークオブジェクトポインタ
 * @param encoder_path onnxファイルのパス名(UTF16)
 * @param decoder_path onnxファイルのパス名(UTF16)
 * @param source_path Tokenizerのmodelファイルのパス名(UTF16)
 * @param target_path Tokenizerのmodelファイルのパス名(UTF16)
 * @param prefix      T5のprefix (UTF8)、FuguMTの場合はNULL
 * @param post_process_type AILIA_SPEECH_POST_PROCESS_TYPE_*
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set AI model for post process (UTF16)
 * @param net A network instance pointer
 * @param encoder_path The path name to the onnx file (UTF16)
 * @param decoder_path The path name to the onnx file (UTF16)
 * @param source_path The path name to the tokenizer model file (UTF16)
 * @param target_path The path name to the tokenizer model file (UTF16)
 * @param prefix      The prefix of T5 (UTF8), NULL for FuguMT
 * @param post_process_type AILIA_SPEECH_POST_PROCESS_TYPE_*
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenPostProcessFileW(struct AILIASpeech* net, const wchar_t* encoder_path, const wchar_t* decoder_path, const wchar_t* source_path, const wchar_t* target_path, const char* prefix, int post_process_type);

/**
 * \~japanese
 * @brief 話者分離に適用するAIモデルを指定します。(MBSC)
 * @param net ネットワークオブジェクトポインタ
 * @param segmentation_path onnxファイルのパス名(MBSC)
 * @param embedding_path onnxファイルのパス名(MBSC)
 * @param type AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set AI model for speaker diarization (MBSC)
 * @param net A network instance pointer
 * @param segmentation_path The path name to the onnx file (MBSC)
 * @param embedding_path The path name to the onnx file (MBSC)
 * @param type AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenDiarizationFileA(struct AILIASpeech* net, const char* segmentation_path, const char* embedding_path, int type);

/**
 * \~japanese
 * @brief 話者分離に適用するAIモデルを指定します。(UTF16)
 * @param net ネットワークオブジェクトポインタ
 * @param segmentation_path onnxファイルのパス名(UTF16)
 * @param embedding_path onnxファイルのパス名(UTF16)
 * @param type AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Set AI model for speaker diarization (UTF16)
 * @param net A network instance pointer
 * @param segmentation_path The path name to the onnx file (UTF16)
 * @param embedding_path The path name to the onnx file (UTF16)
 * @param type AILIA_SPEECH_DIARIZATION_TYPE_PYANNOTE_AUDIO
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechOpenDiarizationFileW(struct AILIASpeech* net, const wchar_t* segmentation_path, const wchar_t* embedding_path, int type);

/**
 * \~japanese
 * @brief 音声をキューに投入します。
 * @param net ネットワークオブジェクトポインタ
 * @param src PCMデータ（チャンネルインタリーブ、ステレオの場合はLRLR順、PCMは-1.0〜1.0のレンジ）
 * @param channels チャンネル数
 * @param samples チャンネルあたりのサンプル数
 * @param sampling_rate サンプリングレート（Hz）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Push PCM data to queue
 * @param net A network instance pointer
 * @param src The input pcm data (channel interleave, LRLR order for stereo, -1.0 to 1.0 pcm range)
 * @param channels The number of pcm channels
 * @param samples The number of pcm samples per channel
 * @param sampling_rate The sampling rate (Hz)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API
ailiaSpeechPushInputData(struct AILIASpeech* net, const float* src, unsigned int channels, unsigned int samples, unsigned int sampling_rate);

/**
 * \~japanese
 * @brief 音声のキューへの投入を終了します。
 * @param net ネットワークオブジェクトポインタ
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   音声ファイルの末尾であることを通知することで、30秒分のデータが存在しなくてもailiaSpeechBufferedが1を返すようになります。
 *   ailiaSpeechFinalizeInputDataを実行後、ailiaSpeechPushInputDataの実行前に、ailiaSpeechResetTranscribeStateを呼び出す必要があります。
 *
 * \~english
 * @brief Finalize input PCM data to queue
 * @param net A network instance pointer
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   By signaling the end of the audio file, ailiaSpeechBuffered will return 1 even if 30 seconds worth of data does not exist.
 *   You must call ailiaSpeechResetTranscribeState after executing ailiaSpeechFinalizeInputData and before executing ailiaSpeechPushInputData.
 */
int AILIA_API
ailiaSpeechFinalizeInputData(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief 音声認識を行うために十分なデータが存在するかどうかを判定します。
 * @param net ネットワークオブジェクトポインタ
 * @param buffered 存在フラグ（1で存在、0で存在しない）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Determines if there is enough data to perform speech recognition.
 * @param net A network instance pointer
 * @param buffered Is data exist (1 : Exist, 0 : Not Exist)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API ailiaSpeechBuffered(struct AILIASpeech* net, unsigned int* buffered);

/**
 * \~japanese
 * @brief VADで発話の区切りが検出されたかどうかを判定します。
 * @param net ネットワークオブジェクトポインタ
 * @param buffered 検出フラグ（1で検出、0で未検出）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   ailiaSpeechBufferedと異なり、30秒分のデータが蓄積されても1を返さず、
 *   speech_sec以上の発話の後にno_speech_sec以上の無音が続いた場合にのみ1を返します。
 *   ボイスコマンドの待ち受けなど、発話単位で認識を行う場合に使用します。
 *   発話開始前の無音と、speech_secに満たない雑音は破棄されるため、長い無音の後の発話も先頭から認識されます。
 *   ailiaSpeechFinalizeInputDataを呼び出した場合は、区切りがなくても1を返します。
 *   発話が続く間は区切りが検出されるまでデータを蓄積します。ailiaSpeechTranscribeは1回あたり最大30秒を処理するため、
 *   30秒を超える発話は1が返される間ailiaSpeechTranscribeを繰り返し呼び出すことで処理されます。
 *   蓄積する長さを制限する場合は、ailiaSpeechGetPositionで未処理のフレーム数を確認してください。
 *   事前にailiaSpeechSetSilentThresholdで判定しきい値を設定する必要があります。
 *   1が返された場合はailiaSpeechTranscribeを呼び出してください。
 *
 * \~english
 * @brief Determines whether the end of an utterance has been detected by VAD.
 * @param net A network instance pointer
 * @param buffered Is detected (1 : Detected, 0 : Not Detected)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Unlike ailiaSpeechBuffered, this function does not return 1 just because 30 seconds worth of data has been accumulated.
 *   It returns 1 only when speech of speech_sec or longer is followed by silence of no_speech_sec or longer.
 *   Use this function to recognize audio per utterance, such as waiting for voice commands.
 *   Silence before the utterance and noise shorter than speech_sec are discarded, so speech after a long silence is recognized from its beginning.
 *   It also returns 1 without a boundary after ailiaSpeechFinalizeInputData is called.
 *   While speech continues, data is accumulated until a boundary is detected. Since ailiaSpeechTranscribe processes at most 30 seconds per call,
 *   speech longer than 30 seconds is processed by calling ailiaSpeechTranscribe repeatedly while this function returns 1.
 *   To limit the accumulated length, check the number of unprocessed frames with ailiaSpeechGetPosition.
 *   The detection threshold must be set in advance using ailiaSpeechSetSilentThreshold.
 *   When 1 is returned, call ailiaSpeechTranscribe.
 */
int AILIA_API ailiaSpeechVadBuffered(struct AILIASpeech* net, unsigned int* buffered);

/**
 * \~japanese
 * @brief 全てのデータの処理が完了したかどうかを判定します。
 * @param net ネットワークオブジェクトポインタ
 * @param complete 完了フラグ（1で完了、0で完了していない）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Determines whether all data has been processed.
 * @param net A network instance pointer
 * @param complete Is processing complete (1 : Complete, 0 : Not Complete)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API
ailiaSpeechComplete(struct AILIASpeech* net, unsigned int* complete);

/**
 * \~japanese
 * @brief プロンプトの設定を行います。
 * @param net ネットワークオブジェクトポインタ
 * @param prompt promptとなるテキスト(UTF8)
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す
 *
 * \~english
 * @brief Set prompt.
 * @param net A network instance pointer
 * @param prompt The text of prompt (UTF8)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API
ailiaSpeechSetPrompt(struct AILIASpeech* net, const char* prompt);

/**
 * \~japanese
 * @brief 制約の設定を行います。
 * @param net ネットワークオブジェクトポインタ
 * @param constraint 制約となるテキスト(UTF8)
 * @param type 制約モード (AILIA_SPEECH_CONSTRAINT_*)
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す
 *
 * \~english
 * @brief Set constraint.
 * @param net A network instance pointer
 * @param constraint The text of constraint (UTF8)
 * @param type The type of constraint (AILIA_SPEECH_CONSTRAINT_*)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API
ailiaSpeechSetConstraint(struct AILIASpeech* net, const char* constraint, int type);

/**
 * \~japanese
 * @brief 言語設定を行います。
 * @param net ネットワークオブジェクトポインタ
 * @param language 言語コード（en, jaなど）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す
 * @details
 *   languageに"auto"を指定すると自動選択を行います。
 *
 * \~english
 * @brief Set language.
 * @param net A network instance pointer
 * @param language Language code (en, ja, etc)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   If you set "auto" to language, language will automatically detected.
 */
int AILIA_API
ailiaSpeechSetLanguage(struct AILIASpeech* net, const char* language);

/**
 * \~japanese
 * @brief 無音判定の閾値を設定します。
 * @param net ネットワークオブジェクトポインタ
 * @param silent_threshold  有音判定のしきい値（標準値0.5）
 * @param speech_sec    有音区間の時間（秒数）（標準値1.0）
 * @param no_speech_sec 無音区間の時間（秒数）（標準値1.0）
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す
 * @details
 *   有音区間が一定以上存在する場合に無音区間が一定時間以上続いた場合に30secを待たずに滞留しているバッファを処理します。
 *
 * \~english
 * @brief Set silent threshold.
 * @param net A network instance pointer
 * @param silent_threshold  volume threshold (Standard value 0.5)
 * @param speech_sec    speech time (sec) (Standard value 1.0)
 * @param no_speech_sec no_speech time (sec) (Standard value 1.0)
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   If there are more than a certain number of sounded sections, and if the silent section lasts for a certain amount of time or more,
 *   the remaining buffer is processed without waiting for 30 seconds.
 */
int AILIA_API
ailiaSpeechSetSilentThreshold(struct AILIASpeech* net, float silent_threshold, float speech_sec, float no_speech_sec);

/**
 * \~japanese
 * @brief 認識の途中結果を取得するコールバックを設定します。
 * @param net ネットワークオブジェクトポインタ
 * @param callback コールバック
 * @param handle コールバックに渡されるハンドル
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   返値は解放する必要はありません。
 *   文字列の有効期間は次にailiaSpeechのAPIを呼ぶまでです。
 *
 * \~english
 * @brief Set a callback to get intermediate results of recognition.
 * @param net A network instance pointer
 * @param callback callback
 * @param handle handle for callback
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   The return value does not have to be released.
 *   The string is valid until the next ailiaSpeech API function is called.
 */
int AILIA_API
ailiaSpeechSetIntermediateCallback(struct AILIASpeech* net, AILIA_SPEECH_USER_API_INTERMEDIATE_CALLBACK callback, void* handle);

/**
 * \~japanese
 * @brief 音声認識を行います。
 * @param net ネットワークオブジェクトポインタ
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   認識した結果はailiaSpeechGetText APIで取得します。
 *
 * \~english
 * @brief Perform speech recognition
 * @param net A network instance pointer
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Get the recognition result with ailiaSpeechGetText API.
 */
int AILIA_API
ailiaSpeechTranscribe(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief 後処理を行います。
 * @param net ネットワークオブジェクトポインタ
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   認識した結果はailiaSpeechGetText APIで取得します。
 *
 * \~english
 * @brief Execute post process
 * @param net A network instance pointer
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Get the recognition result with ailiaSpeechGetText API.
 */
int AILIA_API
ailiaSpeechPostProcess(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief 認識したテキストの数を取得します。
 * @param net ネットワークオブジェクトポインタ
 * @param count テキストの数
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Get recognized text count
 * @param net A network instance pointer
 * @param count Text count
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 */
int AILIA_API
ailiaSpeechGetTextCount(struct AILIASpeech* net, unsigned int* count);

/**
 * \~japanese
 * @brief 認識したテキストを取得します。
 * @param net ネットワークオブジェクトポインタ
 * @param text テキスト
 * @param version AILIA_SPEECH_TEXT_VERSION
 * @param idx テキストのインデックス
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   返値は解放する必要はありません。
 *   文字列の有効期間は次にailiaSpeechのAPIを呼ぶまでです。
 *
 * \~english
 * @brief Get recognized text
 * @param net A network instance pointer
 * @param text Text
 * @param version AILIA_SPEECH_TEXT_VERSION
 * @param idx Text index
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   The return value does not have to be released.
 *   The string is valid until the next ailiaSpeech API function is called.
 */
int AILIA_API
ailiaSpeechGetText(struct AILIASpeech* net, AILIASpeechText* text, unsigned int version, unsigned int idx);

/**
 * \~japanese
 * @brief ポストプロセス対象のテキストを設定します。
 * @param net ネットワークオブジェクトポインタ
 * @param text テキスト
 * @param version AILIA_SPEECH_TEXT_VERSION
 * @param idx テキストのインデックス
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   音声認識を使用せず、ポストプロセスのみを使用する場合に使用します。
 *   文字列は内部バッファにコピーされるため、呼び出し後に解放することができます。
 *   idxがailiaSpeechGetTextCountよりも大きい場合、自動的に内部バッファが拡張されます。
 *
 * \~english
 * @brief Set postprocess text
 * @param net A network instance pointer
 * @param text Text
 * @param version AILIA_SPEECH_TEXT_VERSION
 * @param idx Text index
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Used when using only post-processing without using speech recognition.
 *   Since the string is copied to the internal buffer, it can be released after the call.
 *   If idx is larger than ailiaSpeechGetTextCount, the internal buffer will be automatically expanded.
 */
int AILIA_API
ailiaSpeechSetText(struct AILIASpeech* net, const AILIASpeechText* text, unsigned int version, unsigned int idx);

/**
 * \~japanese
 * @brief ネットワークオブジェクトを破棄します。
 * @param net ネットワークオブジェクトポインタ
 *
 * \~english
 * @brief It destroys the network instance.
 * @param net A network instance pointer
 */
void AILIA_API ailiaSpeechDestroy(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief ネットワークオブジェクトの内部状態を初期化します。
 * @param net ネットワークオブジェクトポインタ
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   このAPIを呼び出すことで、前回のデコード結果などの内部状態を初期化します。
 *   このAPIを呼び出した後、モデルを再び開く必要はありません。
 *   ailiaSpeechOpenModelFile、ailiaSpeechSetIntermediateCallback、ailiaSpeechSetLanguage、ailiaSpeechSetSilentThreshold、ailiaSpeechSetPromptのステートは保持されます。
 *
 * \~english
 * @brief It resets the network instance.
 * @param net A network instance pointer
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   By calling this API, the internal state such as the previous decoding result is initialized.
 *   There is no need to reopen the model after calling this API.
 *   The states of ailiaSpeechOpenModelFile, ailiaSpeechSetIntermediateCallback, ailiaSpeechSetLanguage, ailiaSpeechSetSilentThreshold, ailiaSpeechSetPrompt are preserved.
 */
int AILIA_API ailiaSpeechResetTranscribeState(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief エラーの詳細を返します
 * @param net   ネットワークオブジェクトポインタ
 * @return
 *   エラー詳細
 * @details
 *   返値は解放する必要はありません。
 *   文字列の有効期間は次にailiaSpeechのAPIを呼ぶまでです。
 *   モデルが暗号化されている場合は空文字を返します。
 *
 * \~english
 * @brief Returns the details of errors.
 * @param net   The network instance pointer
 * @return
 *   Error details
 * @details
 *   The return value does not have to be released.
 *   The string is valid until the next ailiaSpeech API function is called.
 *   If model is encrypted, this function returns empty string.
 */
const char* AILIA_API ailiaSpeechGetErrorDetail(struct AILIASpeech* net);

/**
 * \~japanese
 * @brief 現在の端末に対応するQNNモデル名を取得します。
 * @param model_name QNNモデル名の格納先（例: "sm8475"）。返された文字列は
 *   libraryが所有するため、呼び出し側で解放しないでください。
 * @return
 *   成功した場合は \ref AILIA_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   返される名前はailia_speech_compile_qnnが生成する.qnnパッケージのファイル名に
 *   含まれるSoC名と一致します。
 *   この呼び出しでQNN plug-in（ailia_speech_qnn）を初めて遅延loadします。
 *   未対応SoCでは \ref AILIA_STATUS_OTHER_ERROR 、plug-inが存在しない場合は
 *   \ref AILIA_STATUS_UNIMPLEMENTED を返します。
 *
 * \~english
 * @brief Gets the QNN model name for the current device.
 * @param model_name Storage for the QNN model name (for example, "sm8475").
 *   The library owns the returned string; the caller must not free it.
 * @return
 *   If this function is successful, it returns  \ref AILIA_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   The returned name matches the SoC name in the .qnn package filenames emitted by
 *   ailia_speech_compile_qnn.
 *   This call lazily loads the QNN plug-in (ailia_speech_qnn).
 *   An unsupported SoC returns \ref AILIA_STATUS_OTHER_ERROR. A missing plug-in returns
 *   \ref AILIA_STATUS_UNIMPLEMENTED.
 */
int AILIA_API ailiaSpeechGetQNNModelName(const char** model_name);

/**
 * \~japanese
 * @brief 現在の端末に対応する事前コンパイル済みパッケージ用のモデル名を取得します。
 * @param model_name モデル名の格納先（例: "mt6991"、"qcs6490"）。失敗時はNULL。
 *   返された文字列はライブラリが所有するため、呼び出し側で解放しないでください。
 * @return
 *   成功時は \ref AILIA_STATUS_SUCCESS 、model_name がNULLの場合は
 *   \ref AILIA_STATUS_INVALID_ARGUMENT 、それ以外の失敗時はエラーコードを返します。
 * @details
 *   インスタンスは不要です。MediaTek SoCを検出した場合はNeuronプラグインをロードせずに
 *   モデル名を返します。それ以外ではQNNプラグインを遅延ロードしてモデル名を取得します。
 *   Android 11 以前などで SoC 情報を取得できず、NPU の検出も利用できない場合は
 *   \ref AILIA_STATUS_UNIMPLEMENTED を返します。
 *
 * \~english
 * @brief Gets the model name used in precompiled package filenames for the current device.
 * @param model_name Storage for the model name (for example, "mt6991" or "qcs6490"), or NULL on failure.
 *   The library owns the returned string.
 * @return
 *   \ref AILIA_STATUS_SUCCESS on success, \ref AILIA_STATUS_INVALID_ARGUMENT
 *   for a null output pointer, or an error code otherwise.
 * @details
 *   No instance is required. If a MediaTek SoC is detected, the function returns
 *   its model name without loading the Neuron plug-in. Otherwise it loads the QNN
 *   plug-in on demand to query the model name.
 *   On Android 11 and earlier, SoC information may be unavailable.
 *   If NPU detection is unavailable, the function returns \ref AILIA_STATUS_UNIMPLEMENTED.
 */
int AILIA_API ailiaSpeechGetModelName(const char** model_name);

/**
 * \~japanese
 * @brief QNNのグラフスイッチングを設定します。
 * @param net ネットワークインスタンスのポインタ
 * @param enable 0: 無効（既定値）、1: 有効
 * @return 成功時は \ref AILIA_STATUS_SUCCESS 、引数が不正な場合は
 *   \ref AILIA_STATUS_INVALID_ARGUMENT 、モデルを開いた後は \ref AILIA_STATUS_INVALID_STATE 。
 * @details
 *   ailiaSpeechCreateの後、ailiaSpeechOpenModelFileの前に呼び出してください。
 *   .qnnモデルのグラフを必要に応じて切り替え、HTPの常駐メモリを削減します。
 *   切り替えにより推論時間が増える場合があります。ONNXモデルには影響しません。
 *
 * \~english
 * @brief Configures QNN graph switching.
 * @param net The network instance pointer
 * @param enable 0: disabled (default), 1: enabled
 * @return \ref AILIA_STATUS_SUCCESS on success, \ref AILIA_STATUS_INVALID_ARGUMENT
 *   for invalid arguments, or \ref AILIA_STATUS_INVALID_STATE after opening a model.
 * @details
 *   Call after ailiaSpeechCreate and before ailiaSpeechOpenModelFile.
 *   Graphs in a .qnn model are switched on demand to reduce resident HTP memory.
 *   Switching may increase inference time. ONNX models are unaffected.
 */
int AILIA_API ailiaSpeechSetQNNGraphSwitching(struct AILIASpeech* net, int enable);

#ifdef UNICODE
#define ailiaSpeechOpenModelFile ailiaSpeechOpenModelFileW
#define ailiaSpeechOpenVadFile ailiaSpeechOpenVadFileW
#define ailiaSpeechOpenDiarizationFile ailiaSpeechOpenDiarizationFileW
#define ailiaSpeechOpenDictionaryFile ailiaSpeechOpenDictionaryFileW
#define ailiaSpeechOpenPostProcessFile ailiaSpeechOpenPostProcessFileW
#else
#define ailiaSpeechOpenModelFile ailiaSpeechOpenModelFileA
#define ailiaSpeechOpenVadFile ailiaSpeechOpenVadFileA
#define ailiaSpeechOpenDiarizationFile ailiaSpeechOpenDiarizationFileA
#define ailiaSpeechOpenDictionaryFile ailiaSpeechOpenDictionaryFileA
#define ailiaSpeechOpenPostProcessFile ailiaSpeechOpenPostProcessFileA
#endif

#ifdef __cplusplus
}
#endif
#endif /* !defined(INCLUDED_AILIA_SPEECH) */
