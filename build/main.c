#include "Decoder.h"

#include "stackmem_state.h"
#include "mallinfo_state.h"

extern int wma_decode_superframe(AVCodecContext *avctx, 
                                 void *data, int *data_size,
                                 uint8_t *buf, int buf_size,
                                 WriteDataCallback callback);
FILE *outfile = NULL;
void WriteDataToFile(const void* data, size_t size) {  
    fwrite(data, 1, size, outfile);  
}

#define LIMIT_SHORT_VAL(val) \
    do { \
        if (val > 32767) { \
            val = 32767; \
        } else if (val < -32768) { \
            val = -32768; \
        } \
    } while (0)

static int16_t calc_mix(int16_t a, float b) {
    float sum = a + b;
    LIMIT_SHORT_VAL(sum);
    return lrintf(sum);
}

static int16_t limitFloatToShort(float a) {
    LIMIT_SHORT_VAL(a);
    return lrintf(a);
}

int main(int argc,char ** argv)
{
    // printf("%d\n", calc_mix(32767, 35000.23));
    // int16_t b = limitFloatToShort(0.51);
    // printf("%d\n", b);
    // return 0;

    const char* top = stack_usage_fill(STACK_TEST_TAG, STACK_TEST_SIZE);

    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/huatong.wma";  // pkt size = 5945
    
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/dukou.wma";  // 带视频封面 45-4+16=57
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/meirenyu_192K.wma";  // 43-4+16=55
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/meirenyu_error.wma";  // 43-4+16=55
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/weileshui.wma";  // pkt size = 5945  53-4+16=65
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/weileshui2.wma";  // pkt size = 5945  53-4+16=65
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/1k-48000.wma";  // pkt size = 
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/1k_44100.wma";  // pkt size = 
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/ykzzldx_error.wma";  // pkt size = 
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/dukou_error.wma";  // pkt size = 
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/1K_mine.wma";  // pkt size = 
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/ykzzldx_320K.wma";  // 带视频封面  45-4+16=57
    char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/zuimeitianxia.wma";  // 42-4+16=54
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/l_r_diffrent.wma";  // 42-4+16=54
    // char *inputFilename = "/Work/audio_algo/zy/CODEC/test_wma/twsxxn.wma";

    char *outputFilename= "/Work/audio_algo/zy/CODEC/test_wma/out_wma3.pcm";  
    
    AVCodec *codec = NULL;			  // Codec
    AVCodecContext *c = NULL;		  // Codec Context
    AVPacket pkt;
    AVFormatContext *ic = NULL;
    
    int out_size, size, len, i;
    uint8_t *outbuf = NULL;
    uint8_t *inbuf_ptr;
    // FILE *outfile = NULL;
    unsigned int written = 0;

    
    avcodec_init();
    avcodec_register_all();
    av_register_all();
    
    if(av_open_input_file(&ic, inputFilename, NULL, 0, NULL) < 0)
    {
        printf("Error: could not open file %s\n", inputFilename);
        exit(1);
    }
    
    for(i = 0; i < ic->nb_streams; i++)
    {
        c = &ic->streams[i]->codec;
        if(c->codec_type == CODEC_TYPE_AUDIO)
        {
            break;
        }
    }
    
    av_find_stream_info(ic);
    codec = avcodec_find_decoder(c->codec_id);
    if (!codec)
    {
        fprintf(stderr, "Error: codec not found\n");
        exit(1);
    }
    
    /* open it */
    int codec_ret = avcodec_open(c, codec);
    if (codec_ret < 0)
    {
        fprintf(stderr, "Error: could not open codec\n");
        exit(1);
    } else if (codec_ret == 10) {
        printf("is use_bit_reservoir\n");
    }

    outfile = fopen(outputFilename, "wb");
    if (!outfile) {
        fprintf(stderr, "Error: not open to write output file\n");
        exit(1);
    }
    print_mallinfo("before malloc");
    outbuf = (uint8_t *)malloc(AVCODEC_MAX_AUDIO_FRAME_SIZE);
    print_mallinfo("before decode");
    ////////////////////----------------decoding----------------------
    int cnt = 0;
    int total_size = 0;
    for(;;)
    {
        int av_read_frame_ret =  av_read_frame(ic, &pkt);
        if (av_read_frame_ret < 0) {
            if (av_read_frame_ret == -100)
                continue;
            break;
        }
        // print_mallinfo("read_frame");
        size = pkt.size;
        inbuf_ptr = pkt.data;
        if (size == 0)
        {
            break;
        }
        printf("[%d]pkt size = %d\n", cnt++, size);
//        fwrite(inbuf_ptr, 1, size, outfile);

//        while(0)
        while (size > 0)
        {
            // len = avcodec_decode_audio(c, (short *)outbuf, &out_size,
            //                            inbuf_ptr, size);

            len = wma_decode_superframe(c, (short *)outbuf, &out_size,
                                       inbuf_ptr, size, WriteDataToFile);
            if (len < 0)
            {
                break;
            }
            print_mallinfo("cur mem");
            print_stack_used("cur stack", top);
            // if (out_size <= 0)
            // {
            //     continue;
            // }
            
            // if (out_size > 0)
            // {
            // 	printf("out size = %d\n", out_size);
            //     if(fwrite(outbuf, 1, out_size, outfile) <= 0)
            //     {
            //         fprintf(stderr, "Error: not data write in output file\n");
            //         goto end;
            //     }
            //     written += out_size;
            // }
            size -= len;
            inbuf_ptr += len;
        }
        av_free_packet(&pkt);
    }
    
    fprintf(stderr, "\n");
//    if(rewrite_header(outfile, written))
//    {
//        fprintf(stderr, "Error: not rewrite WAV header in output file\n");
//        goto end;
//    }
    if(outfile)
    {
        fclose(outfile);
    }
    if(outbuf)
    {
        free(outbuf);
    }
    if(c)
    {
        avcodec_close(c);
    }
    if(ic)
    {
        av_close_input_file(ic);
    }
    printf("finish\n");
    return 0;
end:
    if(outfile)
        fclose(outfile);
    if(outbuf)
        free(outbuf);
    if(c)
        avcodec_close(c);
    if(ic)
        av_close_input_file(ic);
    exit(1);
}


