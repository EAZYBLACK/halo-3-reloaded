#ifndef SOUND_SOUND_XAUDIO_EFFECT_RADIO_H
#define SOUND_SOUND_XAUDIO_EFFECT_RADIO_H
#include <xtl.h>
#include <xaudio.h>
#include <xaudfx.h>
#include <stddef.h>

// Makes a voice sound as if it came over a radio: automatic gain control, a compressor, and two filters whose
// settings are stored but not applied.
#pragma pack(push, 1)
struct s_sound_xaudio_effect_radio_params
{
    bool bypass;
    float master_gain;
    bool enable_agc;
    float agc_target;
    bool enable_compressor;
    float threshold;
    float ratio;
    float knee;
    float makeup_gain;
    float limit;
    bool enable_lowpass;
    float lowpass_frequency;
    float lowpass_q;
    bool enable_bandpass;
    float bandpass_frequency;
    float bandpass_q;
    float bandpass_gain;
};
#pragma pack(pop)
typedef char sound_xaudio_effect_radio_params_size[(sizeof(s_sound_xaudio_effect_radio_params) == 53) ? 1 : -1];

// The last k_length values, oldest overwritten first (k_length must be a power of two to use oldest and push).
template<long k_length, typename t_type>
struct s_delay_line
{
    t_type data[k_length];
    long read_index;

    __forceinline t_type oldest() const
    {
        return data[(read_index + 1) & (k_length - 1)];
    }
    __forceinline void push(t_type value)
    {
        read_index = (read_index + 1) & (k_length - 1);
        data[read_index] = value;
    }
};

struct s_biquad
{
    void initialize(float a0, float a1, float a2, float b0, float b1, float b2);

    float a1;
    float a2;
    float b1;
    float b2;
    float ab0;
    s_delay_line<3, float> x;
    s_delay_line<2, float> y;
};
typedef char biquad_size[(sizeof(s_biquad) == 0x30) ? 1 : -1];

struct s_compressor_coefficients
{
    float a;
    float b;
    float c;
    float d;
};

class c_sound_xaudio_effect_base : public IXAudioEffect
{
public:
    c_sound_xaudio_effect_base();

    static void operator delete(void *) {}

    virtual unsigned long STDMETHODCALLTYPE AddRef();
    virtual unsigned long STDMETHODCALLTYPE Release();
    virtual long STDMETHODCALLTYPE GetInfo(XAUDIOFXINFO *info);
    virtual long STDMETHODCALLTYPE GetParam(unsigned char parameter_id, unsigned char parameter_type, XAUDIOFXPARAM *parameter);
    virtual long STDMETHODCALLTYPE SetParam(unsigned char parameter_id, unsigned char parameter_type, const XAUDIOFXPARAM *parameter);
    virtual long STDMETHODCALLTYPE GetContext(void **context);
    virtual long STDMETHODCALLTYPE Process(IXAudioFrameBuffer *input, IXAudioFrameBuffer *output);
    virtual ~c_sound_xaudio_effect_base() {}
    virtual long Initialize(const XAUDIOFXINIT *init, IXAudioBatchAllocator *allocator) { return 0; }
    virtual void copy_parameters(void *destination, const void *source);
    virtual void do_process(float *samples, long channel_count, s_sound_xaudio_effect_radio_params *params, bool parameters_changed) = 0;

    long reference_count;
    void *context;
    __declspec(align(8)) RTL_CRITICAL_SECTION lock;
    s_sound_xaudio_effect_radio_params params;
    s_sound_xaudio_effect_radio_params pending_params;
    bool parameters_changed;
};

typedef char sound_xaudio_effect_base_lock_offset[(sizeof(void *) != 4 || ((offsetof(c_sound_xaudio_effect_base, lock) == 0x10))) ? 1 : -1];

class c_sound_xaudio_effect_radio : public c_sound_xaudio_effect_base
{
public:
    c_sound_xaudio_effect_radio();

    static void *operator new(size_t size, IXAudioBatchAllocator *allocator) { return allocator->Alloc(size); }

    virtual void do_process(float *samples, long channel_count, s_sound_xaudio_effect_radio_params *params, bool parameters_changed);

    void waveshaper(float *input, float *output, s_sound_xaudio_effect_radio_params *params);
    void calculate_compressor_coefficients(float t, float r, float k);

    float table[256];
    s_compressor_coefficients m_coefficients;
    s_biquad m_lowpass;
    s_biquad m_bandpass;
    s_delay_line<256, float> m_input_amplitude_window;
    float m_input_amplitude_accumulator;
    s_delay_line<256, float> m_output_amplitude_window;
    float m_output_amplitude_accumulator;
};

typedef char sound_xaudio_effect_radio_lowpass_offset[(sizeof(void *) != 4 || ((offsetof(c_sound_xaudio_effect_radio, m_lowpass) == 1192))) ? 1 : -1];
typedef char sound_xaudio_effect_radio_input_window_offset[(sizeof(void *) != 4 || ((offsetof(c_sound_xaudio_effect_radio, m_input_amplitude_window) == 1288))) ? 1 : -1];
typedef char sound_xaudio_effect_radio_table_offset[(sizeof(void *) != 4 || ((offsetof(c_sound_xaudio_effect_radio, table) == 152))) ? 1 : -1];
typedef char sound_xaudio_effect_radio_size[(sizeof(void *) != 4 || ((sizeof(c_sound_xaudio_effect_radio) == 3352))) ? 1 : -1];
#endif
