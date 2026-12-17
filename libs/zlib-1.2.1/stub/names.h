/* Not part of zlib: this project's file, passed with --preinclude to every unit of the
   zlib 1.2.1 copy. The image links zlib 1.2.5 too, which defines the same names, so this
   copy is compiled under the analysis names of config/eur/symbols.txt. Each address was
   found by compiling the unaltered 1.2.1 source and matching the function or table in the
   image (notes/COMPILER.md). inflate_fast is the function inflate calls in the image: it
   is not the inflate_fast of this source, which is not linked. */
#ifndef ZLIB121_NAMES_H
#define ZLIB121_NAMES_H

#define _tr_align           fn_00D604B8
#define _tr_flush_block     fn_00D607B8
#define _tr_init            fn_00D60F0C
#define _tr_stored_block    fn_00D61058
#define adler32             fn_00D6122C
#define build_tree          fn_00D61404
#define compress_block      fn_00D624B0
#define crc32               fn_00D62D68
#define crc32_big           fn_00D63240
#define deflate             fn_00D63DB0
#define deflate_fast        fn_00D6486C
#define deflate_slow        fn_00D65598
#define deflate_stored      fn_00D66554
#define deflateEnd          fn_00D643C4
#define deflateInit2_       fn_00D6448C
#define deflateInit_        fn_00D64708
#define deflateReset        fn_00D64734
#define fill_window         fn_00D66D08
#define flush_pending       fn_00D672EC
#define inflate             fn_00D6CC08
#define inflate_fast        fn_00D6E448
#define inflate_table       fn_00D6E908
#define inflateEnd          fn_00D6E2A8
#define inflateInit2_       fn_00D6E304
#define scan_tree           fn_00D88400
#define send_tree           fn_00D88620
#define updatewindow        fn_00D8B864
#define zcalloc             fn_00D8C304
#define zcfree              fn_00D8C30C
#define _dist_code          lbl_00E4371C
#define _length_code        lbl_00E4391C
#define base_dist           lbl_00E43A90
#define base_length         lbl_00E43A1C
#define bl_order            lbl_00E43210
#define configuration_table lbl_00E3B2F4
#define crc_table           lbl_00E41028
#define dbase               lbl_00E430A4
#define dext                lbl_00E430E4
#define distfix             lbl_00E3BB6C
#define extra_blbits        lbl_00E43B08
#define extra_dbits         lbl_00E43198
#define extra_lbits         lbl_00E43124
#define lbase               lbl_00E43028
#define lenfix              lbl_00E3B36C
#define lext                lbl_00E43066
#define my_version          lbl_00E31BC0
#define order               lbl_00E3BBEC
#define static_bl_desc      lbl_01058540
#define static_d_desc       lbl_0105852C
#define static_dtree        lbl_00E436A4
#define static_l_desc       lbl_01058518
#define static_ltree        lbl_00E43224
#define z_errmsg            lbl_00E43B54

/* Functions of this source that the image does not hold (the original link dropped
   inflateInit_; inflateReset is inlined in inflateInit2_). zlib 1.2.5 defines the same names in
   symbols.txt, so they are renamed out of its way. The prefix is ours, not a real name. */
#define inflateInit_        unlinked_inflateInit_
#define inflateReset        unlinked_inflateReset

#endif
