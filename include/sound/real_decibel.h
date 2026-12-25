#ifndef SOUND_REAL_DECIBEL_H
#define SOUND_REAL_DECIBEL_H

struct real_decibel
{
    float value;

    // March 2007 sound_manager.obj, 0x8289d1c8/0x8289d220; to_real at 0x82a353f0.
    float to_real() const { return value; }
    real_decibel &operator+=(const real_decibel &other)
    {
        value += other.value;
        return *this;
    }
    real_decibel operator+(const real_decibel &other) const
    {
        real_decibel result = *this;
        return result += other;
    }
    bool operator<(const real_decibel &other) const { return value < other.value; }
    bool operator<=(const real_decibel &other) const { return value <= other.value; }
    // March 2007 sound_manager.obj, 0x8289d270.
    bool operator>(const real_decibel &other) const { return value > other.value; }
};

typedef char real_decibel_size[(sizeof(real_decibel) == 4) ? 1 : -1];

#endif // SOUND_REAL_DECIBEL_H
