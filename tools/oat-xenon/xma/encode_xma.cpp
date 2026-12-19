// XDK adapter. T4 uses XMA1 for resident samples and XMA2 for loose streams.
// Input consists of little-endian (bytes, channels, Hz, loop samples) and
// interleaved signed PCM16. The caller owns a fresh private work directory.
// Output records contain the HRESULT, sizes, format, seek table and XMA data.
#ifdef WAW_XDK_ABI
using DWORD = unsigned int;
using BYTE = unsigned char;
struct Input {
    unsigned short tag, channels;
    DWORD rate, bytesPerSec;
    unsigned short align, bits;
    BYTE extension[24];
    const void* data;
    DWORD bytes, loopStart, loopLength;
    BYTE speaker[2];
};
static_assert(sizeof(Input) == 64);
extern "C" {
    long XMAInMemoryEncoder(DWORD, const Input*, DWORD, DWORD,
                            void**, DWORD*, void**, DWORD*, DWORD**, DWORD*);
    long XAudio2XMAEncoder(DWORD, const Input*, DWORD, DWORD, DWORD,
                            void**, DWORD*, void**, DWORD*, DWORD**, DWORD*);
    void* malloc(unsigned long long);
    void free(void*);
    __declspec(dllimport) void* CreateFileA(const char*, DWORD, DWORD, void*, DWORD, DWORD, void*);
    __declspec(dllimport) int ReadFile(void*, void*, DWORD, DWORD*, void*);
    __declspec(dllimport) int WriteFile(void*, const void*, DWORD, DWORD*, void*);
    __declspec(dllimport) int CloseHandle(void*);
}
#else
#define WIN32_LEAN_AND_MEAN
#define XMA_ENABLE_OLD_FORMATS
#include <windows.h>
#include <xmaencoder.h>
#include <cstdlib>
#endif

static bool writeAll(void* file, const void* p, DWORD n) {
    DWORD got = 0;
    return !n || (WriteFile(file, p, n, &got, nullptr) && got == n);
}

static int convert(void* in, void* out) {
    for (;;) {
        DWORD job[4], got = 0;
        if (!ReadFile(in, job, sizeof(job), &got, nullptr)) return 11;
        if (!got) return 0;
        if (got != sizeof(job)) return 12;
        const DWORD bytes = job[0], channels = job[1], rate = job[2], loop = job[3];
        if (bytes < 2 || bytes > 256u * 1024u * 1024u || channels < 1 ||
            channels > 2 || bytes % (2 * channels) || rate < 8000 || rate > 48000 ||
            loop > bytes / (2 * channels) || loop % 128) return 13;
        void* pcm = malloc(bytes);
        if (!pcm || !ReadFile(in, pcm, bytes, &got, nullptr) || got != bytes) return 14;

#ifdef WAW_XDK_ABI
        Input args{};
        args.tag = 1;
        args.channels = static_cast<unsigned short>(channels);
        args.rate = rate;
        args.bytesPerSec = 2 * rate * channels;
        args.align = static_cast<unsigned short>(2 * channels);
        args.bits = 16;
        args.data = pcm;
        args.bytes = bytes;
        args.loopLength = loop;
        args.speaker[0] = channels == 2 ? 1 : 4;
        args.speaker[1] = channels == 2 ? 2 : 0;
        void* format = nullptr;
#else
        XMAENCODERSTREAM args{};
        auto& w = args.Format.Format;
        w.wFormatTag = WAVE_FORMAT_PCM;
        w.nChannels = static_cast<WORD>(channels);
        w.nSamplesPerSec = rate;
        w.nAvgBytesPerSec = 2 * rate * channels;
        w.nBlockAlign = static_cast<WORD>(2 * channels);
        w.wBitsPerSample = 16;
        args.pBuffer = pcm;
        args.BufferSize = bytes;
        args.LoopLength = loop;
        args.SpeakerAssignment[0] = channels == 2 ? XMA_SPEAKER_LEFT : XMA_SPEAKER_CENTER;
        args.SpeakerAssignment[1] = channels == 2 ? XMA_SPEAKER_RIGHT : 0;
#ifdef WAW_XMA2_STREAM
        XMA2WAVEFORMATEX* format = nullptr;
#else
        XMAWAVEFORMAT* format = nullptr;
#endif
#endif
        void* data = nullptr;
        DWORD sizes[4]{}, *seek = nullptr;
#ifdef WAW_XMA2_STREAM
        // Native T4 streams use 4 KiB blocks and cumulative seek entries.
        if (loop) { free(pcm); return 18; }
        sizes[0] = static_cast<DWORD>(XAudio2XMAEncoder(
            1, &args, 60, 0, 4, &data, &sizes[3], &format, &sizes[1], &seek, &sizes[2]));
#else
        sizes[0] = static_cast<DWORD>(XMAInMemoryEncoder(
            1, &args, 60, loop ? 1 : 0, &data, &sizes[3], &format, &sizes[1], &seek, &sizes[2]));
#endif
        free(pcm);
        if (!writeAll(out, sizes, sizeof(sizes))) return 15;
        if (sizes[0]) return 16;
        if (!writeAll(out, format, sizes[1]) || !writeAll(out, seek, sizes[2]) ||
            !writeAll(out, data, sizes[3])) return 17;
        free(data);
        free(seek);
        free(format);
    }
}

int main() {
    void* in = CreateFileA("pcm.jobs", 0x80000000u, 1, nullptr, 3, 128, nullptr);
    if (in == reinterpret_cast<void*>(-1)) return 1;
    void* out = CreateFileA("xma.result", 0x40000000u, 0, nullptr, 1, 128, nullptr);
    const int status = out == reinterpret_cast<void*>(-1) ? 2 : convert(in, out);
    if (status != 2) CloseHandle(out);
    CloseHandle(in);
    return status;
}
