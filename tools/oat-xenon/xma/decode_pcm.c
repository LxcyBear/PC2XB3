// Convert a genuine source RIFF (PCM, MS ADPCM or XWMA) or an encoded XMA
// validation RIFF to interleaved, signed 16-bit PCM using system FFmpeg.
// All conversions preserve mono/stereo channel count. No synthesized padding.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswresample/swresample.h>
#include <libavutil/error.h>

static int convert(SwrContext *swr, const AVFrame *frame, FILE *out, int channels) {
    const int n = frame ? frame->nb_samples : 0;
    const int available = swr_get_out_samples(swr, n);
    if (available <= 0) return available;
    uint8_t *pcm = NULL;
    int rc = av_samples_alloc(&pcm, NULL, channels, available, AV_SAMPLE_FMT_S16, 0);
    if (rc < 0) return rc;
    rc = swr_convert(swr, &pcm, available,
                     frame ? (const uint8_t **)frame->extended_data : NULL, n);
    if (rc > 0 && fwrite(pcm, channels * 2, rc, out) != (size_t)rc) rc = AVERROR(EIO);
    av_free(pcm);
    return rc;
}

#define REQUIRE(expr) do { rc = (expr); if (rc < 0) { \
    fprintf(stderr, "%s failed at %d: %s\n", #expr, __LINE__, av_err2str(rc)); \
    goto cleanup; } } while (0)

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: decode_pcm input.wav output.pcm target_hz\n");
        return 1;
    }
    const int rate = atoi(argv[3]);
    if (rate < 8000 || rate > 48000) return 1;
    av_log_set_level(AV_LOG_ERROR);
    AVFormatContext *input = NULL;
    AVCodecContext *ctx = NULL;
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    SwrContext *swr = NULL;
    FILE *out = NULL;
    int rc = 0, count = 0;
    if (!packet || !frame) return 1;
    REQUIRE(avformat_open_input(&input, argv[1], NULL, NULL));
    REQUIRE(avformat_find_stream_info(input, NULL));
    const AVCodec *codec = NULL;
    REQUIRE(av_find_best_stream(input, AVMEDIA_TYPE_AUDIO, -1, -1, &codec, 0));
    const int si = rc;
    ctx = avcodec_alloc_context3(codec);
    if (!ctx) { rc = AVERROR(ENOMEM); goto cleanup; }
    REQUIRE(avcodec_parameters_to_context(ctx, input->streams[si]->codecpar));
    ctx->flags |= AV_CODEC_FLAG_BITEXACT;
    REQUIRE(avcodec_open2(ctx, codec, NULL));
    const int channels = ctx->ch_layout.nb_channels;
    if ((channels != 1 && channels != 2) || !ctx->sample_rate) {
        rc = AVERROR_INVALIDDATA; goto cleanup;
    }
    REQUIRE(swr_alloc_set_opts2(&swr, &ctx->ch_layout, AV_SAMPLE_FMT_S16, rate,
                                 &ctx->ch_layout, ctx->sample_fmt, ctx->sample_rate, 0, NULL));
    REQUIRE(swr_init(swr));
    out = fopen(argv[2], "wbx");
    if (!out) { rc = AVERROR(errno); goto cleanup; }
    for (;;) {
        rc = av_read_frame(input, packet);
        int done = rc == AVERROR_EOF;
        if (!done) {
            if (rc < 0) goto cleanup;
            if (packet->stream_index != si) { av_packet_unref(packet); continue; }
        }
        REQUIRE(avcodec_send_packet(ctx, done ? NULL : packet));
        av_packet_unref(packet);
        for (;;) {
            rc = avcodec_receive_frame(ctx, frame);
            if (rc == AVERROR(EAGAIN) || rc == AVERROR_EOF) break;
            if (rc < 0) goto cleanup;
            REQUIRE(convert(swr, frame, out, channels));
            count += rc;
            av_frame_unref(frame);
        }
        if (done) break;
    }
    do {
        REQUIRE(convert(swr, NULL, out, channels));
        count += rc;
    } while (rc);
    if (!count) { rc = AVERROR_INVALIDDATA; goto cleanup; }
    printf("%s %d %d %d %d\n", codec->name, ctx->sample_rate, channels, rate, count);
cleanup:
    if (out && fclose(out)) rc = AVERROR(EIO);
    av_packet_free(&packet);
    av_frame_free(&frame);
    swr_free(&swr);
    avcodec_free_context(&ctx);
    avformat_close_input(&input);
    return rc < 0 ? 1 : 0;
}
