#include <stdio.h>
#include <stdint.h>

#include "bitboard.h"
#include "position.h"

bitboard sq_mask[81];
bitboard file_mask[9];
bitboard rank_mask[9];
bitboard all_one_mask;
bitboard all_zero_mask;
bitboard in_front_mask[2][9];
bitboard enemy_mask[2];
bitboard lance_attack_mask[2][81][128];
bitboard rook_attack_rank_to_mask[81][2];
__m256i bishop_attack_to_mask[81][2];
bitboard king_attack_mask[81];
bitboard gold_attack_mask[2][81];
bitboard silver_attack_mask[2][81];
bitboard knight_attack_mask[2][81];
bitboard pawn_attack_mask[2][81];
bitboard between_mask[81][81];
bitboard star_mask[81];
bitboard neighbor_5x5_mask[81];
bitboard lance_attack_to_edge[2][81];
bitboard bishop_attack_to_edge[81];
bitboard rook_attack_to_edge[81];
bitboard horse_attack_to_edge[81];
bitboard dragon_attack_to_edge[81];
bitboard gold_check_table[2][81];
bitboard silver_check_table[2][81];
bitboard knight_check_table[2][81];
bitboard lance_check_table[2][81];
bitboard pawn_check_table[2][81];
bitboard bishop_check_table[2][81];
bitboard horse_check_table[2][81];
const int slide[81] = {
	1,1,1,1,1,1,1,1,1,
	10,10,10,10,10,10,10,10,10,
	19,19,19,19,19,19,19,19,19,
	28,28,28,28,28,28,28,28,28,
	37,37,37,37,37,37,37,37,37,
	46,46,46,46,46,46,46,46,46,
	55,55,55,55,55,55,55,55,55,
	1,1,1,1,1,1,1,1,1,
	10,10,10,10,10,10,10,10,10
};


//座標sqごとにbitが立っている配列を生成している
void new_sq_mask(void) {
	for (int i = 0; i < 63; i++) {
		sq_mask[i].p[0] = (int64_t)1 << i;
		sq_mask[i].p[1] = 0x00;
	}
	for (int i = 63; i < 81; i++){
		sq_mask[i].p[0] = 0x00;
		sq_mask[i].p[1] = (int64_t)1 << (i - 63);
	}
}

void new_file_mask(void) {
	for (int i = 0; i < 7; i++) {
		file_mask[i].p[0] = (int64_t)0x1ff << (9 * i);
		file_mask[i].p[1] = 0x00;
	}
	for (int i = 7; i < 9; i++) {
		file_mask[i].p[0] = 0x00;
		file_mask[i].p[1] = (int64_t)0x1ff << (9 * (i - 7));
	}
}

void new_rank_mask(void) {
	for (int i = 0; i < 9; i++) {
		rank_mask[i].p[0] = (int64_t)0x40201008040201 << i;
		rank_mask[i].p[1] = (int64_t)0x201 << i;
	}
}

void new_all_one_mask(void) {
	all_one_mask.p[0] = 0x7fffffffffffffff;
	all_one_mask.p[1] = 0x000000000003ffff;
}

void new_all_zero_mask(void) {
	all_zero_mask.m = _mm_setzero_si128();
}

// Rankを指定するとそのRankより前段のRankをbitで埋めていく。カラーによって前段の方向は反対になる
// RankMaskが設定されていることが前提、AllZeroBBが設定されていることが前提
void new_in_front_mask(void) {
	in_front_mask[black][0] = all_zero_mask;
	in_front_mask[black][1] = rank_mask[0];
	in_front_mask[black][2].m = _mm_or_si128(in_front_mask[black][1].m, rank_mask[1].m);
	in_front_mask[black][3].m = _mm_or_si128(in_front_mask[black][2].m, rank_mask[2].m);
	in_front_mask[black][4].m = _mm_or_si128(in_front_mask[black][3].m, rank_mask[3].m);
	in_front_mask[black][5].m = _mm_or_si128(in_front_mask[black][4].m, rank_mask[4].m);
	in_front_mask[black][6].m = _mm_or_si128(in_front_mask[black][5].m, rank_mask[5].m);
	in_front_mask[black][7].m = _mm_or_si128(in_front_mask[black][6].m, rank_mask[6].m);
	in_front_mask[black][8].m = _mm_or_si128(in_front_mask[black][7].m, rank_mask[7].m);
	in_front_mask[white][8] = all_zero_mask;
	in_front_mask[white][7] = rank_mask[8];
	in_front_mask[white][6].m = _mm_or_si128(in_front_mask[white][7].m, rank_mask[7].m);
	in_front_mask[white][5].m = _mm_or_si128(in_front_mask[white][6].m, rank_mask[6].m);
	in_front_mask[white][4].m = _mm_or_si128(in_front_mask[white][5].m, rank_mask[5].m);
	in_front_mask[white][3].m = _mm_or_si128(in_front_mask[white][4].m, rank_mask[4].m);
	in_front_mask[white][2].m = _mm_or_si128(in_front_mask[white][3].m, rank_mask[3].m);
	in_front_mask[white][1].m = _mm_or_si128(in_front_mask[white][2].m, rank_mask[2].m);
	in_front_mask[white][0].m = _mm_or_si128(in_front_mask[white][1].m, rank_mask[1].m);
}

// 敵陣を表現する。Black側だとRank1,2,3のbitが立っている、White側だとRank7,8,9のbitが立っている
// RankMaskが設定されていることが前提条件
void new_enemy_mask(void) {
	enemy_mask[black].m = _mm_or_si128(_mm_or_si128(rank_mask[rank1].m, rank_mask[rank2].m), rank_mask[rank3].m);
	enemy_mask[white].m = _mm_or_si128(_mm_or_si128(rank_mask[rank7].m, rank_mask[rank8].m), rank_mask[rank9].m);
}

// new_lance_attack関数のヘルパー関数,sq座標があるfile_maskから1段と9段のbitを除いたbitBoardを返す
// all_one_maskとのAndNotはC/C++のチルダ演算子（bit反転）と同等の演算となる
//rank1  0     0    0       rank1とrank9はlanceにとって死駒になるので移動可能範囲から除外する
//       x     x    x　　　　つまりlance_block_maskは座標sq軸のlanceの移動可能範囲（block）を表す
//       ...   ...  ...
//       sq    x    x
//       x     x    x
//       x     sq   x 
//       x     x    sq
// rank9 0     0    0 
bitboard lance_block_mask(const int sq) {
	bitboard bb;
	bb.m = _mm_andnot_si128(_mm_or_si128(rank_mask[rank1].m, rank_mask[rank9].m), all_one_mask.m);
	bb.m = _mm_and_si128(file_mask[set_file(sq)].m, bb.m);
	return bb;
}

// 渡されたbitBoardを0から80までスキャンして最初bitが立っていたindexを返す,1つもビットが立っていなかったらfalseを返す
// LSB側からの最初の1bitを0にする(LSBから削っていくことで、次の１bitが最初に立っているbitになる)
int first_one_from(bitboard* bb) {
	unsigned long sq;
	if (bb->p[0] != 0) {
		_BitScanForward64(&sq, bb->p[0]);
		bb->p[0] = bb->p[0] & (bb->p[0] - 1);
		return (int)sq;
	}
	if (bb->p[1] != 0) {
		_BitScanForward64(&sq, bb->p[1]);
		bb->p[1] = bb->p[1] & (bb->p[1] - 1);
		return (int)sq + 63;
	}
	return -1; // ビットが立っていない場合は-1を返す
}

// NewLanceAttack関数のヘルパー関数、bbが盤の状態を表すbitBoard
// occはindex_to_occupied関数で生成されたlanceの移動可能範囲のなかで駒を置いたパターンを表すbitBoard
// 指定されたcolor,指定された座標sqにlanceが置かれたとして、そのlanceから上、下に利きを記録する
// 最後にcolorでblackなら上向きの利きを、whiteなら下向きの利きにマスクして返す
// sq5eでoccのパターンが97(0x61)の場合
//    sq  occ(97)   lanceの利き in_front_mask[color=black][rank5] andした結果
// 5a     0          0          1                                 0
// 5b     1          1          1                                 1
// 5c     0          1          1                                 1
// 5d     0          1          1                                 1
// 5e x   0          0          0                                 0
// 5f     0          1          0                                 0
// 5g     1          1          0                                 1
// 5h     1          0          0                                 0
// 5i     0          0          0                                 0
bitboard lance_attack_calc(const int color, const int square, const bitboard occ) {
	int f = set_file(square);
	bitboard bb = all_zero_mask;
	//上方向
	for(int r = set_rank(square); r > rank1; ){
		r -= 1;
		int sq = set_square(f, r);
		set_biton(sq, &bb);
		if (is_biton(sq, occ)) {
			break;
		}
	}
	//下方向
	for (int r = set_rank(square); r <  rank9; ) {
		r += 1;
		int sq = set_square(f, r);
		set_biton(sq, &bb);
		if (is_biton(sq, occ)) {
			break;
		}
	}
	bb.m = _mm_and_si128(bb.m, in_front_mask[color][set_rank(square)].m);
	return bb;
}

// NewPawnAttack関数のヘルパー関数
// blockはsq座標に応じたlanceの移動可能範囲を表すbitBoard
// idxはパターン番号0から127までの番号がある。
// sq lanceの移動範囲 idx 
//                   0 1 2 3 4 ... 14 ... 120 ... 127   この128のパターンをresultにbitboardとして写取っている
// 5b x              0 1 0 1 0     0      0       1 
// 5c x              0 0 1 1 0     1      0       1
// 5d x              0 0 0 0 1     1      0       1
// 5e x              0 0 0 0 0     1      1       1
// 5f x              0 0 0 0 0     0      1       1
// 5g x              0 0 0 0 0     0      1       1
// 5h x              0 0 0 0 0     0      0       0
// lanceの移動可能範囲のなかで駒を置けるパターンは2^7=128通りあるので、idxは0から127までの番号がある。そのパターンを
// sq座標ごとに128個の配列に保存しておく
bitboard index_to_occupied(const int idx, const bitboard block_mask) {
	bitboard tmp = block_mask;
	bitboard result;
	result = all_zero_mask;
	for(int i = 0;i < 7;i++){
		int sq = first_one_from(&tmp);
		if(sq == -1){
			printf("Error: [%s : %d : %s()]\n", __FILE__, __LINE__, __func__);
			exit(1);
		}
		if((idx & (1 << i))>0){
			set_biton(sq, &result);
		}
	}
	return result;
}

// lanceの利きbitboardを生成する
void new_lance_attack_mask(void) {
	for(int c = black;c <= white; c++){
		for (int sq = sq1a; sq <= sq9i;sq++) {
			bitboard block_mask = lance_block_mask(sq);
			for(int i=0; i < 128; i++){
				bitboard occ = index_to_occupied(i,block_mask);
				lance_attack_mask[c][sq][i] = lance_attack_calc(c,sq,occ);
			}
		}
	}
}

// lanceの利きを返す
bitboard lance_attack(const int c, const int sq, const bitboard occ) {
	int part = (int)(sq > sq7i);
	int index = (occ.p[part] >> (slide[sq])) & 127;
	return lance_attack_mask[c][sq][index];
}

// 飛車の利きの右方向と角の利きの右上、右下方向を求める時に使う。
// byte単位でリバースする。bit単位ではない
bitboard byte_reverse(bitboard bb) {
	const __m128i shuffle = _mm_set_epi8(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
	bb.m = _mm_shuffle_epi8(bb.m, shuffle);
	return bb;
}

// hi_in,lo_inの上位64bitを抜き出して１つの128bitレジスタ(hi_out)を構成する
// hi_in,lo_inの下位64bitを抜き出して１つの128bitレジスタ(lo_out)を構成する
void unpack(const bitboard hi_in,const bitboard lo_in, bitboard* hi_out, bitboard* lo_out) {
	hi_out->m = _mm_unpackhi_epi64(lo_in.m, hi_in.m);
	lo_out->m = _mm_unpacklo_epi64(lo_in.m, hi_in.m);
}

// -1を引くことによってsqからの利きを生成する 
void decrement(const bitboard hi_in, const bitboard lo_in, bitboard* hi_out, bitboard* lo_out) {
	hi_out->m = _mm_add_epi64(hi_in.m, _mm_cmpeq_epi64(lo_in.m, _mm_setzero_si128()));
	lo_out->m = _mm_add_epi64(lo_in.m, _mm_set1_epi64x(-1LL));
}

// 座標s	qごとの飛車の横利きをrook_attack_rank_to_mask配列に保存しておく
void new_rook_attack_rank_to_mask(void) {
	for (int f = file1; f <= file9; f++) {
		for (int r = rank1; r <= rank9; r++) {
			bitboard left = all_zero_mask;
			bitboard right = all_zero_mask;
			//sq座標から左方向
			for (int f2 = f + 1; f2 <= file9; f2++) {
				left.m = _mm_or_si128(left.m,sq_mask[set_square(f2, r)].m);
			}
			//sq座標から右方向
			for (int f2 = f - 1; f2 >= file1; f2-=1) {
				right.m = _mm_or_si128(right.m,sq_mask[set_square(f2, r)].m);
			}
			bitboard right_rev = byte_reverse(right);
			bitboard hi, lo;
			unpack(right_rev, left, &hi, &lo);
			rook_attack_rank_to_mask[set_square(f, r)][0] = lo;
			rook_attack_rank_to_mask[set_square(f, r)][1] = hi;
		}
	}
}

// 局面(occ)に応じて飛車の横利きを返す
bitboard rook_attack_rank(const int sq,const bitboard occ) {
	bitboard hi, lo, t1, t0;
	const bitboard mask_lo = rook_attack_rank_to_mask[sq][0];
	const bitboard mask_hi = rook_attack_rank_to_mask[sq][1];
	bitboard rocc = byte_reverse(occ);
	unpack(rocc, occ, &hi, &lo);
	hi.m = _mm_and_si128(hi.m, mask_hi.m);
	lo.m = _mm_and_si128(lo.m, mask_lo.m);
	decrement(hi, lo, &t1, &t0);
	t1.m = _mm_and_si128(_mm_xor_si128(t1.m, hi.m), mask_hi.m);
	t0.m = _mm_and_si128(_mm_xor_si128(t0.m, lo.m), mask_lo.m);
	unpack(t1, t0, &hi, &lo);
	bitboard result;
	result.m = _mm_or_si128(byte_reverse(hi).m, lo.m);
	return result;
}

// sq座標からrook縦の利きを返す
bitboard rook_attack_file(const int sq, const bitboard occ) {
	int part = (int)(sq > sq7i);
	int index = (occ.p[part] >> (slide[sq])) & 127;
	bitboard bb;
	bb.m = _mm_or_si128(lance_attack_mask[black][sq][index].m, lance_attack_mask[white][sq][index].m);
	return bb;
}

//rookの縦と横の利きbitboardを合成して返す
bitboard rook_attack(const int sq, const bitboard occ) {
	bitboard bb;
	bb.m = _mm_or_si128(rook_attack_rank(sq, occ).m, rook_attack_file(sq, occ).m);
	return bb;
}

bitboard dragon_attack(const int sq, const bitboard occ) {
	bitboard bb;
	bb.m = _mm_or_si128(rook_attack(sq, occ).m, king_attack_mask[sq].m);
	return bb;
}

//nw  ne
// \ /
// / \
//sw  se
void new_bishop_attack_to_mask(void) {
	int bishop_delta[4] = {
		delta_nw,	//左上
		delta_sw,	//左下
		delta_ne,	//右上
		delta_se	//右下
	};
	for (int f = file1; f <= file9; f++) {
		for (int r = rank1; r <= rank9; r++) {
			int sq = set_square(f, r);
			bitboard bishop_to_bb[4];
			for (int i = 0; i < 4; i++) {
				bitboard bb = all_zero_mask;
				int delta = bishop_delta[i];
				// 四方にそれぞれリーチを伸ばし壁に突き当たるまで歩進する
				int sq2 = sq;
				for (;;) {
					if ((delta == delta_nw || delta == delta_ne) && set_rank(sq2) == rank1) break;
					if ((delta == delta_sw || delta == delta_se) && set_rank(sq2) == rank9) break;
					if ((delta == delta_nw || delta == delta_sw) && set_file(sq2) == file9) break;
					if ((delta == delta_ne || delta == delta_se) && set_file(sq2) == file1) break;
					sq2 += delta;
					bb.m = _mm_or_si128(bb.m, sq_mask[sq2].m);
				}
				bishop_to_bb[i] = bb;
			}
			bishop_to_bb[2] = byte_reverse(bishop_to_bb[2]);
			bishop_to_bb[3] = byte_reverse(bishop_to_bb[3]);
			__m256i bm = _mm256_castsi128_si256(_mm_set_epi64x(bishop_to_bb[2].p[0], bishop_to_bb[0].p[0]));
			bishop_attack_to_mask[sq][0] = _mm256_inserti128_si256(bm, _mm_set_epi64x(bishop_to_bb[3].p[0], bishop_to_bb[1].p[0]), 1);
			bm = _mm256_castsi128_si256(_mm_set_epi64x(bishop_to_bb[2].p[1], bishop_to_bb[0].p[1]));
			bishop_attack_to_mask[sq][1] = _mm256_inserti128_si256(bm, _mm_set_epi64x(bishop_to_bb[3].p[1], bishop_to_bb[1].p[1]), 1);
		}
	}
}

// hi_in,lo_inの上位64bitを抜き出して１つの256bitレジスタ(hi_out)を構成する
// hi_in,lo_inの下位64bitを抜き出して１つの256bitレジスタ(lo_out)を構成する
// lo_in = [a3,a2 | a1,a0]	配列並びと同じように右側がMSB左がLSB 
// hi_in = [b3,b2 | b1,b0]
// hi_out = [a3,b3 | a1,b1]
// lo_out = [a2,b2 | a0,b0]
void unpack256(const __m256i hi_in, const __m256i lo_in, __m256i* hi_out, __m256i* lo_out) {
	*hi_out = _mm256_unpackhi_epi64(lo_in, hi_in);
	*lo_out = _mm256_unpacklo_epi64(lo_in, hi_in);
}

// -1を引くことによってsqからの利きを生成する 
void decrement256(const __m256i hi_in, const __m256i lo_in, __m256i* hi_out, __m256i* lo_out) {
	*hi_out = _mm256_add_epi64(hi_in, _mm256_cmpeq_epi64(lo_in, _mm256_setzero_si256()));
	*lo_out = _mm256_add_epi64(lo_in, _mm256_set1_epi64x(-1LL));
}

// byte単位でリバースする。bit単位ではない
__m256i byte_reverse256(__m256i bb) {
	const __m256i shuffle = _mm256_set_epi8(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
		0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
	return _mm256_shuffle_epi8(bb, shuffle);
}

//保持している２つの盤面を重ね合わせた利きを返す
__m128i merge256(__m256i bb) {
	return _mm_or_si128(_mm256_castsi256_si128(bb), _mm256_extracti128_si256(bb, 1));
}

//　bishopの利き返す
bitboard bishop_attack(const int sq, const bitboard occ) {
	__m256i mask_lo = bishop_attack_to_mask[sq][0];
	__m256i mask_hi = bishop_attack_to_mask[sq][1];
	__m256i occ2 = _mm256_broadcastsi128_si256(occ.m);
	__m256i rocc2 = _mm256_broadcastsi128_si256(byte_reverse(occ).m);
	__m256i hi, lo, t1, t0;
	unpack256(rocc2, occ2, &hi, &lo);
	hi = _mm256_and_si256(hi, mask_hi);
	lo = _mm256_and_si256(lo, mask_lo);
	decrement256(hi, lo, &t1, &t0);
	t1 = _mm256_and_si256(_mm256_xor_si256(t1 , hi), mask_hi);
	t0 = _mm256_and_si256(_mm256_xor_si256(t0 , lo), mask_lo);
	unpack256(t1, t0, &hi, &lo);
	bitboard bb;
	bb.m = merge256(_mm256_or_si256(byte_reverse256(hi), lo));
	return bb;
}

//horseの利きを返す
bitboard horse_attack(const int sq, const bitboard occ) {
	bitboard bb;
	bb.m = _mm_or_si128(bishop_attack(sq, occ).m, king_attack_mask[sq].m);
	return bb;
}

//king_attack_maskは指定の座標にあるkingの利きbitboardを返す、sq4gにいるkingはsq5f,sq4f,sq3f,sq5g,sq3g,sq5h,sq4h,sq3hにbitが立つ,kingの利きはカラーによって変わらないので、king_attack_maskはカラーを指定する必要がない
void new_king_attack_mask(void) {
	for (int sq = sq1a; sq <= sq9i; sq += 1){
		king_attack_mask[sq].m = _mm_or_si128(rook_attack(sq, all_one_mask).m, bishop_attack(sq, all_one_mask).m);
	}
}

//gold_attack_maskは指定の座標、指定のカラーにあるgoldの利きbitboardを返す、sq4gにいるblack goldはsq5f,sq4f,sq3f,sq5g,sq3g,sq4hにbitが立つ。sq7eにいるwhite goldはsq8f,sq7f,sq6f,sq8e,sq6e,sq7dにbitが立つ
void new_gold_attack_mask(void) {
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			gold_attack_mask[c][sq].m = _mm_or_si128(_mm_and_si128(king_attack_mask[sq].m, in_front_mask[c][set_rank(sq)].m), rook_attack(sq, all_one_mask).m);
		}
	}
}

//silver_attack_maskは指定の座標、指定のカラーにあるsilverの利きbitboardを返す、sq4gにいるblack silverはsq5f,sq4f,sq3f,sq5h,sq3hにbitが立つ。sq7eにいるwhite silverはsq8f,sq7f,sq6f,sq8d,sq6dにbitが立つ
void new_silver_attack_mask(void) {
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			silver_attack_mask[c][sq].m = _mm_or_si128(_mm_and_si128(king_attack_mask[sq].m, in_front_mask[c][set_rank(sq)].m), bishop_attack(sq, all_one_mask).m);
		}
	}
}

// 渡されたbitBoardを0から80までスキャンして最初bitが立っていたindexを返す,ただしそのbitは削除しない
int first_one_from_nodelete(bitboard bb) {
	unsigned long sq;
	if (bb.p[0] != 0) {
		_BitScanForward64(&sq, bb.p[0]);
		return (int)sq;
	}
	if (bb.p[1] != 0) {
		_BitScanForward64(&sq, bb.p[1]);
		return (int)sq + 63;
	}
	return -1; // ビットが立っていない場合は-1を返す
}

// sqを中心に右斜め、左斜めの利きbitboardを返す
void new_star_mask(void) {	
	for (int sq = sq1a; sq <= sq9i; sq++) {
		star_mask[sq].m = _mm_and_si128(silver_attack_mask[black][sq].m, silver_attack_mask[white][sq].m);
	}
}

//knight_attack_maskは指定の座標、指定のカラーにあるknightの利きbitboardを返す、sq4gにいるblack knightは,sq5e,sq3eにbitが立つ。sq7eにいるwhite knightはsq8g,sq6gにbitが立つ
void new_knight_attack_mask(void) {
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			knight_attack_mask[c][sq] = all_zero_mask;
			const bitboard bb = pawn_attack_mask[c][sq];
			if (bb.p[0] > 0 || bb.p[1] > 0) {
				knight_attack_mask[c][sq].m = _mm_and_si128(star_mask[first_one_from_nodelete(bb)].m, in_front_mask[c][set_rank(sq)].m);
			}
		}
	}
}

//pawn_attack_maskは指定の座標、指定のカラーにあるpawnの利きbitboardを返す、sq4gにいるblack pawnはsq4fにbitが立つ。sq7eにいるwhite pawnはsq7fにbitが立つ
void new_pawn_attack_mask(void) {
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			pawn_attack_mask[c][sq].m = _mm_xor_si128(silver_attack_mask[c][sq].m,bishop_attack(sq,all_one_mask).m);
		}
	}
}

//座標sqに駒番pcを置いた時の利きbitboardを返す
bitboard attack_from(int pc, int sq, bitboard occ) {
	switch (pc) {
	case bpawn: return pawn_attack_mask[black][sq];
	case blance: return lance_attack(black, sq, occ);
	case bknight: return knight_attack_mask[black][sq];
	case bsilver: return silver_attack_mask[black][sq];
	case bbishop: return bishop_attack(sq, occ);
	case brook: return rook_attack(sq, occ);
	case bgold:
	case bpropawn:
	case bprolance:
	case bproknight:
	case bprosilver:
		return gold_attack_mask[black][sq];
	case bking: return king_attack_mask[sq];
	case bhorse: return horse_attack(sq, occ);
	case bdragon: return dragon_attack(sq, occ);
	case wpawn: return pawn_attack_mask[white][sq];
	case wlance: return lance_attack(white, sq, occ);
	case wknight: return knight_attack_mask[white][sq];
	case wsilver: return silver_attack_mask[white][sq];
	case wbishop: return bishop_attack(sq, occ);
	case wrook: return rook_attack(sq, occ);
	case wgold:
	case wpropawn:
	case wprolance:
	case wproknight:
	case wprosilver:
		return gold_attack_mask[white][sq];
	case wking: return king_attack_mask[sq];
	case whorse: return horse_attack(sq, occ);
	case wdragon: return dragon_attack(sq, occ);
	}
}

//飛、角の利きの間にあるbitboardをかえす
// sq1 x x x x x sq2 (sq1,sq2のbitは返さない) =>direct_cross
// sq1  => direct_cross 
//  x                            
//  x                             
// sq2       

//sq1   => diect_diag          sq1 =>direct_diag
//   x                        x
//    x                      x
//     x                    x
//      sq2              sq2
void new_between_mask(void) {
	for (int sq1 = sq1a; sq1 <= sq9i; sq1++) {
		for (int sq2 = sq1a; sq2 <= sq9i; sq2++) {
			between_mask[sq1][sq2] = all_zero_mask;
			if (sq1 == sq2) {
				continue;
			}
			const int direct = square_relation(sq1, sq2);
			if (direct & direct_cross) {
				between_mask[sq1][sq2].m = _mm_and_si128(rook_attack(sq1, sq_mask[sq2]).m, rook_attack(sq2, sq_mask[sq1]).m);
			}
			else if (direct & direct_diag) {
				between_mask[sq1][sq2].m = _mm_and_si128(bishop_attack(sq1, sq_mask[sq2]).m, bishop_attack(sq2, sq_mask[sq1]).m);
			}
		}
	}
}

// 障害物がないときのrook,bishop,lance[black],lence[white]の利きbitboard
// edgeは端っこまで伸びきった利きという意味,他から活用されているか疑問
void new_attack_to_edge(void) {
	for (int sq = sq1a; sq <= sq9i; sq++) {
		bitboard occ = all_zero_mask;
		lance_attack_to_edge[black][sq] = lance_attack(black, sq, occ);
		lance_attack_to_edge[white][sq] = lance_attack(white, sq, occ);
		bishop_attack_to_edge[sq] = bishop_attack(sq, occ);
		rook_attack_to_edge[sq] = rook_attack(sq, occ);
		dragon_attack_to_edge[sq].m = _mm_or_si128(rook_attack_to_edge[sq].m, king_attack_mask[sq].m);
		horse_attack_to_edge[sq].m = _mm_or_si128(bishop_attack_to_edge[sq].m, king_attack_mask[sq].m);
	}
}

// 金が次の１手で王手が掛けられる位置bitboard
void new_gold_check_table(void) {
	for (int c = black; c <= white; c++) {
		int opp = opposite_color(c);
		for (int sq = sq1a; sq <= sq9i; sq++) {
			gold_check_table[c][sq] = all_zero_mask;
			bitboard check_bb = gold_attack_mask[opp][sq];
			while (check_bb.p[0] > 0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				gold_check_table[c][sq].m = _mm_or_si128(gold_check_table[c][sq].m ,gold_attack_mask[opp][check_sq].m);
			}
			gold_check_table[c][sq].m = _mm_andnot_si128(_mm_or_si128(sq_mask[sq].m, gold_attack_mask[opp][sq].m), gold_check_table[c][sq].m);
		}
	}
}

// 銀が次の１手で王手が掛けられる位置bitboard
void new_silver_check_table(void) {
	for (int c = black; c <= white; c++) {
		int opp = opposite_color(c);
		for (int sq = sq1a; sq <= sq9i; sq++) {
			silver_check_table[c][sq] = all_zero_mask;
			bitboard check_bb = silver_attack_mask[opp][sq];
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				silver_check_table[c][sq].m = _mm_or_si128(silver_check_table[c][sq].m, silver_attack_mask[opp][check_sq].m);
			}
			const bitboard trank123bb = enemy_mask[c];
			check_bb = gold_attack_mask[opp][sq];
			while (check_bb.p[0]>0 || check_bb.p[1]>0) {
				int check_sq = first_one_from(&check_bb);
				// 移動元が敵陣である位置なら、金に成って王手出来る。
				silver_check_table[c][sq].m = _mm_or_si128(silver_check_table[c][sq].m,_mm_and_si128(silver_attack_mask[opp][check_sq].m , trank123bb.m));
			}
			const bitboard trank4bb = (c == black ? rank_mask[rank4] : rank_mask[rank6]);
			// 移動先が3段目で、4段目に移動したときも、成ることが出来る。
			check_bb.m = _mm_and_si128(gold_attack_mask[opp][sq].m , trank123bb.m);
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				silver_check_table[c][sq].m = _mm_or_si128(silver_check_table[c][sq].m,_mm_and_si128(silver_attack_mask[opp][check_sq].m , trank4bb.m));
			}
			silver_check_table[c][sq].m = _mm_andnot_si128(_mm_or_si128(sq_mask[sq].m, silver_attack_mask[opp][sq].m), silver_check_table[c][sq].m);
		}
	}
}

// 桂が次の１手で王手が掛けられる位置bitboard
void new_knight_check_table(void) {
	for (int c = black; c <= white; c++) {
		int opp = opposite_color(c);
		for (int sq = sq1a; sq <= sq9i; sq++) {
			knight_check_table[c][sq] = all_zero_mask;
			bitboard check_bb = knight_attack_mask[opp][sq];
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				knight_check_table[c][sq].m = _mm_or_si128(knight_check_table[c][sq].m,knight_attack_mask[opp][check_sq].m);
			}
			const bitboard trank123bb = enemy_mask[c];
			check_bb.m = _mm_and_si128(gold_attack_mask[opp][sq].m, trank123bb.m);
			while (check_bb.p[0] > 0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				knight_check_table[c][sq].m = _mm_or_si128(knight_check_table[c][sq].m,knight_attack_mask[opp][check_sq].m);
			}
		}
	}
}

// 香が次の１手で王手が掛けられる位置bitboard
void new_lance_check_table(void) {
	for (int c = black; c <= white; c++) {
		int opp = opposite_color(c);
		for (int sq = sq1a; sq <= sq9i; sq++) {
			lance_check_table[c][sq] = lance_attack_to_edge[opp][sq];
			bitboard trank123bb = enemy_mask[c];
			bitboard check_bb;
			check_bb.m = _mm_and_si128(gold_attack_mask[opp][sq].m, trank123bb.m);
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				lance_check_table[c][sq].m = _mm_or_si128(lance_check_table[c][sq].m,lance_attack_to_edge[opp][check_sq].m);
			}
			lance_check_table[c][sq].m = _mm_andnot_si128(_mm_or_si128(sq_mask[sq].m, pawn_attack_mask[opp][sq].m), lance_check_table[c][sq].m);
		}
	}
}

void new_pawn_check_table(void) {
	for (int c = black; c <= white; c++) {
		int opp = opposite_color(c);
		for (int sq = sq1a; sq <= sq9i; sq++) {
			// 歩で王手になる可能性のあるものは、敵玉から２つ離れた歩(不成での移動) + ksqに敵の金をおいた範囲(enemyGold)に成りで移動できる
			pawn_check_table[c][sq] = all_zero_mask;
			bitboard check_bb = pawn_attack_mask[opp][sq];
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				pawn_check_table[c][sq].m = _mm_or_si128(pawn_check_table[c][sq].m,pawn_attack_mask[opp][check_sq].m);
			}
			const bitboard trank123bb = enemy_mask[c];
			check_bb.m = _mm_and_si128(gold_attack_mask[opp][sq].m, trank123bb.m);
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				pawn_check_table[c][sq].m = _mm_or_si128(pawn_check_table[c][sq].m, pawn_attack_mask[opp][check_sq].m);
			}
			pawn_check_table[c][sq].m = _mm_andnot_si128(sq_mask[sq].m, pawn_check_table[c][sq].m);
		}
	}
}

void new_bishop_check_table(void) {
	bitboard occ = all_zero_mask;
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			bishop_check_table[c][sq] = occ;
			bitboard check_bb = bishop_attack(sq, occ);
			while (check_bb.p[0] > 0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				bishop_check_table[c][sq].m = _mm_or_si128(bishop_check_table[c][sq].m,bishop_attack(check_sq,occ).m);
			}
			const bitboard trank123bb = enemy_mask[c];
			check_bb.m = _mm_and_si128(king_attack_mask[sq].m, trank123bb.m);
			while (check_bb.p[0]>0 || check_bb.p[1]>0) {
				int check_sq = first_one_from(&check_bb);
				// 移動先が敵陣 == 成れる == 王の動き
				bishop_check_table[c][sq].m = _mm_or_si128(bishop_check_table[c][sq].m,bishop_attack(check_sq, occ).m);
			}
			check_bb = king_attack_mask[sq];
			while (check_bb.p[0]>0 || check_bb.p[1] > 0) {
				int check_sq = first_one_from(&check_bb);
				// 移動元が敵陣 == 成れる == 王の動き
				bishop_check_table[c][sq].m = _mm_or_si128(_mm_and_si128(bishop_attack(check_sq, occ).m, trank123bb.m), bishop_check_table[c][sq].m);
			}
			bishop_check_table[c][sq].m = _mm_andnot_si128(_mm_or_si128(sq_mask[sq].m, star_mask[sq].m), bishop_check_table[c][sq].m);
		}
	}
}

void new_horse_check_table(void) {
	bitboard occ = all_zero_mask;
	for (int c = black; c <= white; c++) {
		for (int sq = sq1a; sq <= sq9i; sq++) {
			horse_check_table[c][sq] = occ;
			bitboard check_bb = horse_attack(sq, occ);
			while (check_bb.p[0]>0 || check_bb.p[1]>0) {
				int check_sq = first_one_from(&check_bb);
				horse_check_table[c][sq].m = _mm_or_si128(horse_check_table[c][sq].m, horse_attack(check_sq, occ).m);
			}
			horse_check_table[c][sq].m = _mm_andnot_si128(_mm_or_si128(sq_mask[sq].m,king_attack_mask[sq].m) ,horse_check_table[c][sq].m);
		}
	}
}

// 25近傍
void new_neighbor5x5(void) {
	bitboard occ = all_zero_mask;
	for (int sq = sq1a; sq <= sq9i; sq++) {
		neighbor_5x5_mask[sq] = occ;
		bitboard tobb = king_attack_mask[sq];
		while (tobb.p[0] > 0 || tobb.p[1] > 0) {
			int to = first_one_from(&tobb);
			neighbor_5x5_mask[sq].m = _mm_or_si128(neighbor_5x5_mask[sq].m, king_attack_mask[to].m);
		}
		neighbor_5x5_mask[sq].m = _mm_andnot_si128(sq_mask[sq].m, neighbor_5x5_mask[sq].m);
	}
}

bitboard set_bitboard(const int64_t idx0,const int64_t idx1) {
	bitboard bb;
	bb.p[0] = idx0;
	bb.p[1] = idx1;
	return bb;
}

//引数bbのsq座標にビットが立っていればtrueを返す
bool is_biton(const int sq, const bitboard bb) {
	return !(bool)_mm_testz_si128(sq_mask[sq].m,bb.m);
}

// 引数bbのsq座標にビットを立てる
void set_biton(const int sq, bitboard* bb) {
	bb->m = _mm_or_si128(bb->m, sq_mask[sq].m);
}

//debug用のbitboard表示
void print_bitboard(bitboard bb, const char* msg) {
	char rstr[] = "abcdefghi";
	printf("| %s |\n", msg);
	printf("    9  8  7  6  5  4  3  2  1\n");
	for (int r = 0; r < 9; r++) {
		printf("%c ", rstr[r]);
		for (int f = 8; f >= 0; f -= 1) {
			int sq = set_square(f, r);
			if (is_biton(sq, bb)==true) {
				printf("  X");
			}
			else {
				printf("  .");
			}
		}
		printf("\n");
	}
}
