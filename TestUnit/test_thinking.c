#include <string.h>
#include "unity.h"

#include "../shogi/bitboard.h"
#include "../shogi/position.h"
#include "../shogi/thinking.h"
#include "../shogi/engine.h"
#include "../shogi/stb_ds.h"
#include "../shogi/usi.h"
#include "test_thinking.h"


void test_all_possible(void) {
	// test問題4 創作
	//   9  8  7  6  5  4  3  2  1
	//a  .  .  .  .  .  .  .  v  l
	//b  .  d  .  .  .  h  g  k  .
	//c  .  .  A  a  .  g  s  p  p
	//d  P  .  .  .  .  p  .  .  .
	//e  .  .  .  .  P  .  P  P  .
	//f  .  c  .  P  .  .  .  .  .
	//g  .  .  V  G  .  i  .  .  P
	//h  .  g  .  I  .  .  .  D  .
	//i  C  .  .  K  H  .  .  N  L
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	// test問題4
	strcpy_s(sfen, sfen_str_max, "7+nl/1+r3+bgk1/2+P+p1gspp/P4p3/4P1PP1/1+l1P5/2+NG1+s2P/1g1+S3+R1/+L2K+B2NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	//black側が移動可能な座標
	bitboard bb = all_possible(&hd, opposite_color(white));
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9b, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq7d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	TEST_ASSERT_TRUE(is_biton(sq3f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	//white側が移動可能な座標
	bb = all_possible(&hd, opposite_color(black));
	//print_bitboard(bb, "White possible moves:");
	//print_board(&hd);
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq7d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	TEST_ASSERT_TRUE(is_biton(sq3f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
}

void test_empties(void) {
	// test問題4 創作
	//   9  8  7  6  5  4  3  2  1
	//a  .  .  .  .  .  .  .  v  l
	//b  .  d  .  .  .  h  g  k  .
	//c  .  .  A  a  .  g  s  p  p
	//d  P  .  .  .  .  p  .  .  .
	//e  .  .  .  .  P  .  P  P  .
	//f  .  c  .  P  .  .  .  .  .
	//g  .  .  V  G  .  i  .  .  P
	//h  .  g  .  I  .  .  .  D  .
	//i  C  .  .  K  H  .  .  N  L
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	// test問題4
	strcpy_s(sfen, sfen_str_max, "7+nl/1+r3+bgk1/2+P+p1gspp/P4p3/4P1PP1/1+l1P5/2+NG1+s2P/1g1+S3+R1/+L2K+B2NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bitboard bb = empties(&hd);
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq7d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	TEST_ASSERT_TRUE(is_biton(sq3f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
}

//ヘルパ関数
_Bool judge_str(char* sample, char* correct[], size_t size) {
	for (int i = 0; i < size; i++) {
		if (strcmp(correct[i], sample) == 0) {
			return true;
		}
	}
	return false;
}

void test_generate_ghdk_moves(void) {
// 指し手生成問題1
//	 9  8  7  6  5  4  3  2  1
//a  .  .  .  .  .  .  .  v  .
//b  P  .  .  .  D  .  g  k  .
//c  .  A  .  a  N  g  .  p  .
//d  .  P  .  .  .  p  .  s  .
//e  .  .  .  .  .  .  P  P  .
//f  .  .  .  P  .  .  h  .  p
//g  .  c  V  G  .  i  l  .  P
//h  .  G  .  I  .  .  .  .  .
//i  d  C  .  K  H  .  .  .  L
//P : 5 L : 0 N : 0 S : 1 B : 0 R : 0 G : 0
//p : 2 l : 0 n : 1 s : 0 b : 0 r : 0 g : 0
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	// 指し手生成問題1
	strcpy_s(sfen, sfen_str_max, "7+n1/P3+R1gk1/1+P1+pNg1p1/1P3p1s1/6PP1/3P2+b1p/1+l+NG1+sl1P/1G1+S5/+r+L1K+B3L b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	int us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 2;
	hd.bd->hb->p[wknight] = 1;
	hd.bd->hb->p[bpawn] = 5;
	hd.bd->hb->p[bsilver] = 1;
	char* correct[64];
	for (int i = 0; i < 64; i++) {
		correct[i] = NULL;
	}
	//golds,horse,dragon,kingのテスト
	int* ml = NULL;
	ml = generate_ghdk_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("8i9h");
	correct[1] = _strdup("8i7h");
	correct[2] = _strdup("8i9i");
	correct[3] = _strdup("8i7i");
	correct[4] = _strdup("8h9g");
	correct[5] = _strdup("8h8g");
	correct[6] = _strdup("8h9h");
	correct[7] = _strdup("8h7h");
	correct[8] = _strdup("6h5g");
	correct[9] = _strdup("6h7h");
	correct[10] = _strdup("6h5h");
	correct[11] = _strdup("7g8f");
	correct[12] = _strdup("7g7f");
	correct[13] = _strdup("7g8g");
	correct[14] = _strdup("7g7h");
	correct[15] = _strdup("6g7f");
	correct[16] = _strdup("6g5f");
	correct[17] = _strdup("6g5g");
	correct[18] = _strdup("8c8b");
	correct[19] = _strdup("8c7b");
	correct[20] = _strdup("8c9c");
	correct[21] = _strdup("8c7c");
	correct[22] = _strdup("5i4h");
	correct[23] = _strdup("5i3g");
	correct[24] = _strdup("5i5h");
	correct[25] = _strdup("5i4i");
	correct[26] = _strdup("5b4b");
	correct[27] = _strdup("5b3b");
	correct[28] = _strdup("5b6b");
	correct[29] = _strdup("5b7b");
	correct[30] = _strdup("5b8b");
	correct[31] = _strdup("5b5a");
	correct[32] = _strdup("5b6a");
	correct[33] = _strdup("5b4a");
	correct[34] = _strdup("5b6c");
	correct[35] = _strdup("5b4c");
	correct[36] = _strdup("6i7h");
	correct[37] = _strdup("6i5h");
	correct[38] = _strdup("6i7i");
	int size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(39, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_ghdk_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("2a1b");
	correct[1] = _strdup("2a1a");
	correct[2] = _strdup("2a3a");
	correct[3] = _strdup("3b3c");
	correct[4] = _strdup("3b4b");
	correct[5] = _strdup("3b3a");
	correct[6] = _strdup("6c7d");
	correct[7] = _strdup("6c6d");
	correct[8] = _strdup("6c5d");
	correct[9] = _strdup("6c7c");
	correct[10] = _strdup("6c5c");
	correct[11] = _strdup("6c6b");
	correct[12] = _strdup("4c5d");
	correct[13] = _strdup("4c3d");
	correct[14] = _strdup("4c5c");
	correct[15] = _strdup("4c3c");
	correct[16] = _strdup("4c4b");
	correct[17] = _strdup("8g9h");
	correct[18] = _strdup("8g8h");
	correct[19] = _strdup("8g7h");
	correct[20] = _strdup("8g9g");
	correct[21] = _strdup("8g7g");
	correct[22] = _strdup("8g8f");
	correct[23] = _strdup("4g5h");
	correct[24] = _strdup("4g4h");
	correct[25] = _strdup("4g3h");
	correct[26] = _strdup("4g5g");
	correct[27] = _strdup("4g4f");
	correct[28] = _strdup("3f2g");
	correct[29] = _strdup("3f1h");
	correct[30] = _strdup("3f4e");
	correct[31] = _strdup("3f5d");
	correct[32] = _strdup("3f2e");
	correct[33] = _strdup("3f4f");
	correct[34] = _strdup("3f2f");
	correct[35] = _strdup("3f3e");
	correct[36] = _strdup("9i8i");
	correct[37] = _strdup("9i9h");
	correct[38] = _strdup("9i9g");
	correct[39] = _strdup("9i9f");
	correct[40] = _strdup("9i9e");
	correct[41] = _strdup("9i9d");
	correct[42] = _strdup("9i9c");
	correct[43] = _strdup("9i9b");
	correct[44] = _strdup("9i8h");
	correct[45] = _strdup("2b3c");
	correct[46] = _strdup("2b1c");
	correct[47] = _strdup("2b1b");
	correct[48] = _strdup("2b3a");
	correct[49] = _strdup("2b1a");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(50, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	for (int i = 0;; i++) {
		if (correct[i] != NULL) {
			free(correct[i]);
		}
		else {
			break;
		}
	}
}

void test_generate_br_moves(void) {
	// 指し手生成問題2
//	 9  8  7  6  5  4  3  2  1
//a  l  .  .  .  k  .  .  .  .
//b  .  G  .  g  .  P  .  S  .
//c  .  S  .  .  .  .  P  P  B
//d  .  .  N  .  B  .  n  .  .
//e  .  .  .  .  P  .  .  .  .
//f  .  .  .  N  p  r  n  .  l
//g  .  p  p  .  s  .  .  .  .
//h  .  s  .  p  .  G  .  g  .
//i  r  .  L  .  K  .  L  .  .
//P:5 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
//p:5 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	strcpy_s(sfen, sfen_str_max, "l3k4/1G1g1P1S1/1S4PPB/2N1B1n2/4P4/3Nprn1l/1pp1s4/1s1p1G1g1/r1L1K1L2 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	int us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 5;
	hd.bd->hb->p[bpawn] = 5;
	char* correct[64];
	for (int i = 0; i < 64; i++) {
		correct[i] = NULL;
	}
	//bishopのテスト
	int* ml = NULL;
	ml = generate_br_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("5d4c+");
	correct[1] = _strdup("5d3b+");
	correct[2] = _strdup("5d2a+");
	correct[3] = _strdup("5d6c+");
	correct[4] = _strdup("5d7b+");
	correct[5] = _strdup("5d8a+");
	correct[6] = _strdup("5d4e");
	correct[7] = _strdup("5d3f");
	correct[8] = _strdup("5d6e");
	correct[9] = _strdup("5d7f");
	correct[10] = _strdup("5d8g");
	correct[11] = _strdup("1c2d+");
	correct[12] = _strdup("1c3e+");
	correct[13] = _strdup("1c4f+");
	int size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(14, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//rookのテスト
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_br_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("9i9h+");
	correct[1] = _strdup("9i9g+");
	correct[2] = _strdup("9i9f+");
	correct[3] = _strdup("9i9e+");
	correct[4] = _strdup("9i9d+");
	correct[5] = _strdup("9i9c+");
	correct[6] = _strdup("9i9b+");
	correct[7] = _strdup("9i8i+");
	correct[8] = _strdup("9i7i+");
	correct[9] = _strdup("4f4g+");
	correct[10] = _strdup("4f4h+");
	correct[11] = _strdup("4f4e");
	correct[12] = _strdup("4f4d");
	correct[13] = _strdup("4f4c");
	correct[14] = _strdup("4f4b");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(15, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	// 指し手生成問題3
//	 9  8  7  6  5  4  3  2  1
//a  l  .  .  .  k  .  .  .  .
//b  .  G  .  g  .  P  .  S  .
//c  .  S  .  .  .  .  P  P  B
//d  .  .  N  .  b  .  n  .  .
//e  .  .  .  .  P  .  .  .  .
//f  .  .  .  N  p  r  n  .  l
//g  .  p  p  .  s  .  .  .  .
//h  .  s  .  p  .  G  .  g  .
//i  R  .  L  .  K  .  L  .  .
//P:5 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
//p:5 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0
	strcpy_s(sfen, sfen_str_max, "l3k4/1G1g1P1S1/1S4PPB/2N1b1n2/4P4/3Nprn1l/1pp1s4/1s1p1G1g1/R1L1K1L2 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 5;
	hd.bd->hb->p[bpawn] = 5;
	//手番交代
	hd.bd->turn = black;
	us = hd.bd->turn;
	//black(bishop,rook)のテスト
	ml = generate_br_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("1c2d+");
	correct[1] = _strdup("1c3e+");
	correct[2] = _strdup("1c4f+");
	correct[3] = _strdup("9i9h");
	correct[4] = _strdup("9i9g");
	correct[5] = _strdup("9i9f");
	correct[6] = _strdup("9i9e");
	correct[7] = _strdup("9i9d");
	correct[8] = _strdup("9i9c+");
	correct[9] = _strdup("9i9b+");
	correct[10] = _strdup("9i9a+");
	correct[11] = _strdup("9i8i");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(12, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	//white(bishop,rook)のテスト
	ml = generate_br_moves(&hd, ml, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("5d6e");
	correct[1] = _strdup("5d7f");
	correct[2] = _strdup("5d4e");
	correct[3] = _strdup("5d6c");
	correct[4] = _strdup("5d7b");
	correct[5] = _strdup("5d8a");
	correct[6] = _strdup("5d4c");
	correct[7] = _strdup("5d3b");
	correct[8] = _strdup("5d2a");
	correct[9] = _strdup("4f4g+");
	correct[10] = _strdup("4f4h+");
	correct[11] = _strdup("4f4e");
	correct[12] = _strdup("4f4d");
	correct[13] = _strdup("4f4c");
	correct[14] = _strdup("4f4b");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(15, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	for (int i = 0;; i++) {
		if (correct[i] != NULL) {
			free(correct[i]);
		}
		else {
			break;
		}
	}
}

void test_generate_lns_moves(void) {
	// 指し手生成問題2
	//	 9  8  7  6  5  4  3  2  1
	//a  .  .  .  .  .  .  .  v  .
	//b  P  .  .  .  D  .  g  k  .
	//c  .  A  .  a  N  g  .  p  .
	//d  .  P  .  .  .  p  .  s  .
	//e  .  .  .  .  .  .  P  P  .
	//f  .  .  .  P  .  .  h  .  p
	//g  .  c  V  G  .  i  l  .  P
	//h  .  G  .  I  .  .  .  .  .
	//i  d  C  .  K  H  .  .  .  L
	//P : 5 L : 0 N : 0 S : 1 B : 0 R : 0 G : 0
	//p : 2 l : 0 n : 1 s : 0 b : 0 r : 0 g : 0
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	// 指し手生成問題1
	strcpy_s(sfen, sfen_str_max, "7+n1/P3+R1gk1/1+P1+pNg1p1/1P3p1s1/6PP1/3P2+b1p/1+l+NG1+sl1P/1G1+S5/+r+L1K+B3L b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	int us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 2;
	hd.bd->hb->p[wknight] = 1;
	hd.bd->hb->p[bpawn] = 5;
	hd.bd->hb->p[bsilver] = 1;
	//knightのテスト
	int* ml = NULL;
	ml = generate_lns_moves(&hd, ml, knight,all_possible(&hd, us));
	char* correct[64];
	for (int i = 0; i < 64; i++) {
		correct[i] = NULL;
	}
	//正解データ準備
	correct[0] = _strdup("5c4a+");
	correct[1] = _strdup("5c6a+");
	int size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(2, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//silverのテスト
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, silver, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("2d3e");
	correct[1] = _strdup("2d2e");
	correct[2] = _strdup("2d1e");
	correct[3] = _strdup("2d3c");
	correct[4] = _strdup("2d1c");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(5, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//lanceのテスト
	hd.bd->turn = black;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, lance, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("1i1h");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(1, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, lance, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("3g3h");
	correct[1] = _strdup("3g3h+");
	correct[2] = _strdup("3g3i+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(3, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
//	 9  8  7  6  5  4  3  2  1
//a  l  .  .  .  k  .  .  .  .
//b  .  G  .  g  .  P  .  S  .
//c  .  S  .  .  .  .  P  P  B
//d  .  .  N  .  B  .  n  .  .
//e  .  .  .  .  P  .  .  .  .
//f  .  .  .  N  p  r  n  .  l
//g  .  p  p  .  s  .  .  .  .
//h  .  s  .  p  .  G  .  g  .
//i  r  .  L  .  K  .  L  .  .
//P:5 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
//p:5 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0
	// 指し手生成問題2
	strcpy_s(sfen, sfen_str_max, "l3k4/1G1g1P1S1/1S4PPB/2N1B1n2/4P4/3Nprn1l/1pp1s4/1s1p1G1g1/r1L1K1L2 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 5;
	hd.bd->hb->p[bpawn] = 5;
	//knightのテスト
	ml = generate_lns_moves(&hd, ml, knight, all_possible(&hd, us));
	for (int i = 0; i < 64; i++) {
		correct[i] = NULL;
	}
	//正解データ準備
	correct[0] = _strdup("7d6b+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(1, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, knight, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("3d2f");
	correct[1] = _strdup("3f4h+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(2, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//silverのテスト
	hd.bd->turn = black;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, silver, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("8c9b");
	correct[1] = _strdup("8c7b");
	correct[2] = _strdup("8c9d");
	correct[3] = _strdup("8c9d+");
	correct[4] = _strdup("8c9b+");
	correct[5] = _strdup("8c7b+");
	correct[6] = _strdup("2b3a");
	correct[7] = _strdup("2b2a");
	correct[8] = _strdup("2b1a");
	correct[9] = _strdup("2b3a+");
	correct[10] = _strdup("2b2a+");
	correct[11] = _strdup("2b1a+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(12, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, silver, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("8h8i");
	correct[1] = _strdup("8h8i+");
	correct[2] = _strdup("8h7i");
	correct[3] = _strdup("8h7i+");
	correct[4] = _strdup("8h9g");
	correct[5] = _strdup("8h9g+");
	correct[6] = _strdup("5g5h");
	correct[7] = _strdup("5g5h+");
	correct[8] = _strdup("5g4h");
	correct[9] = _strdup("5g4h+");
	correct[10] = _strdup("5g6f");
	correct[11] = _strdup("5g6f+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(12, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//lanceのテスト
	hd.bd->turn = black;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, lance, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("7i7h");
	correct[1] = _strdup("7i7g");
	correct[2] = _strdup("3i3h");
	correct[3] = _strdup("3i3g");
	correct[4] = _strdup("3i3f");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(5, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	//手番交代
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_lns_moves(&hd, ml, lance, all_possible(&hd, us));
	//正解データ準備
	correct[0] = _strdup("9a9b");
	correct[1] = _strdup("9a9c");
	correct[2] = _strdup("9a9d");
	correct[3] = _strdup("9a9e");
	correct[4] = _strdup("9a9f");
	correct[5] = _strdup("9a9g");
	correct[6] = _strdup("9a9g+");
	correct[7] = _strdup("9a9h");
	correct[8] = _strdup("9a9h+");
	correct[9] = _strdup("1f1g");
	correct[10] = _strdup("1f1g+");
	correct[11] = _strdup("1f1h");
	correct[12] = _strdup("1f1h+");
	correct[13] = _strdup("1f1i+");
	size = arrlen(ml);
	TEST_ASSERT_EQUAL_INT(14, size);
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	for (int i = 0;; i++) {
		if (correct[i] != NULL) {
			free(correct[i]);
		}
		else {
			break;
		}
	}
}


void test_generate_pawn_moves(void) {
//	 9  8  7  6  5  4  3  2  1
//a  .  .  .  .  .  .  .  v  .
//b  P  .  .  .  D  .  g  k  .
//c  .  A  .  a  N  g  .  p  .
//d  .  P  .  .  .  p  .  s  .
//e  .  .  .  .  .  .  P  P  .
//f  .  .  .  P  .  .  h  .  p
//g  .  c  V  G  .  i  l  .  P
//h  .  G  .  I  .  .  .  .  .
//i  d  C  .  K  H  .  .  .  L
//P : 5 L : 0 N : 0 S : 1 B : 0 R : 0 G : 0
//p : 2 l : 0 n : 1 s : 0 b : 0 r : 0 g : 0
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	sfen[0] = '\0';
	// 指し手生成問題1
	strcpy_s(sfen, sfen_str_max, "7+n1/P3+R1gk1/1+P1+pNg1p1/1P3p1s1/6PP1/3P2+b1p/1+l+NG1+sl1P/1G1+S5/+r+L1K+B3L b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	int us = hd.bd->turn;
	hd.bd->hb->p[wpawn] = 2;
	hd.bd->hb->p[wknight] = 1;
	hd.bd->hb->p[bpawn] = 5;
	hd.bd->hb->p[bsilver] = 1;
	char* correct[64];
	for (int i = 0; i < 64; i++) {
		correct[i] = NULL;
	}
	int* ml = NULL;
	ml = generate_pawn_moves(&hd, ml, all_possible(&hd, us));
	//手があっていること。（ただし移動不可手、自殺手、死駒手は除く）
	int size = arrlen(ml);
	//正解データ準備
	correct[0] = _strdup("9b9a+");
	correct[1] = _strdup("6f6e");
	correct[2] = _strdup("3e3d");
	correct[3] = _strdup("2e2d");
	correct[4] = _strdup("1g1f");
	//correct[1] = _strdup("8d8c+");	//本当はNG
	TEST_ASSERT_EQUAL_INT(size, arrlen(ml));
	for(int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct,size));
	}
	arrfree(ml);
	hd.bd->turn = white;
	us = hd.bd->turn;
	ml = generate_pawn_moves(&hd,ml, all_possible(&hd, us));
	size = arrlen(ml);
	correct[0] = _strdup("4d4e");
	correct[1] = _strdup("1f1g+");
	//correct[1] = _strdup("2c2d");	//本当はNG
	TEST_ASSERT_EQUAL_INT(size, arrlen(ml));
	for (int i = 0; i < size; i++) {
		char str[16];
		move_to_usi(ml[i], str);
		TEST_ASSERT_TRUE(judge_str(str, correct, size));
	}
	arrfree(ml);
	for (int i = 0;;i++) {
		if (correct[i] != NULL) {
			free(correct[i]);
		}
		else {
			break;
		}
	}
}

void test_pawn_drop_mask(void) {
	bitboard pawns = set_bitboard(0x402000040001020, 0x2040);
	bitboard bb = pawn_drop_mask(black, pawns);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3f, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	pawns = set_bitboard(0x200800020200820, 0x1020);
	bb = pawn_drop_mask(black, pawns);
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
}

void test_attacks_from(void) {
	/*
	   9  8  7  6  5  4  3  2  1
	a  l  n  s  g  k  g  s  n  l
	b  .  r  .  .  .  .  .  b  .
	c  p  p  p  p  p  p  p  p  p
	d  .  .  .  .  .  .  .  .  .
	e  .  .  .  .  .  B  .  .  P
	f  .  .  .  .  .  .  R  .  .
	g  P  P  P  P  P  P  P  P  .
	h  L  .  .  .  .  .  .  .  .
	i  .  N  S  G  K  G  S  N  L
	*/
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppppp/9/5B2P/6R2/PPPPPPPP1/L8/1NSGKGSNL b - 1");
	set_board(&hd, sfen);

	int* ml = NULL;
	int pc = bpawn;
	for (int sq = sq9g; sq >= sq1g; sq -= 9) {
		ml = attacks_from(&hd, pc, sq, black);
		TEST_ASSERT_EQUAL_INT(1, arrlen(ml));
		TEST_ASSERT_EQUAL_INT(sq - 1, ml[0]);
		arrfree(ml);
	}
	pc = blance;
	ml = attacks_from(&hd, pc, sq1i, black);
	TEST_ASSERT_EQUAL_INT(3, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq1h, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq1g, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq1f, ml[2]);
	arrfree(ml);
	pc = bknight;
	ml = attacks_from(&hd, pc, sq2i, black);
	TEST_ASSERT_EQUAL_INT(2, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq3g, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq1g, ml[1]);
	arrfree(ml);

	pc = bsilver;
	ml = attacks_from(&hd, pc, sq3i, black);
	TEST_ASSERT_EQUAL_INT(3, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq4h, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq3h, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq2h, ml[2]);
	arrfree(ml);
	pc = bbishop;
	ml = attacks_from(&hd, pc, sq4e, black);
	TEST_ASSERT_EQUAL_INT(5, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq5d, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq6c, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq3d, ml[2]);
	TEST_ASSERT_EQUAL_INT(sq2c, ml[3]);
	TEST_ASSERT_EQUAL_INT(sq5f, ml[4]);
	arrfree(ml);
	pc = brook;
	ml = attacks_from(&hd, pc, sq3f, black);
	TEST_ASSERT_EQUAL_INT(11, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq3e, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq3d, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq3c, ml[2]);
	TEST_ASSERT_EQUAL_INT(sq4f, ml[3]);
	TEST_ASSERT_EQUAL_INT(sq5f, ml[4]);
	TEST_ASSERT_EQUAL_INT(sq6f, ml[5]);
	TEST_ASSERT_EQUAL_INT(sq7f, ml[6]);
	TEST_ASSERT_EQUAL_INT(sq8f, ml[7]);
	TEST_ASSERT_EQUAL_INT(sq9f, ml[8]);
	TEST_ASSERT_EQUAL_INT(sq2f, ml[9]);
	TEST_ASSERT_EQUAL_INT(sq1f, ml[10]);
	arrfree(ml);
	pc = bgold;
	ml = attacks_from(&hd, pc, sq4i, black);
	TEST_ASSERT_EQUAL_INT(3, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq5h, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq4h, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq3h, ml[2]);
	arrfree(ml);
	pc = bking;
	ml = attacks_from(&hd, pc, sq5i, black);
	TEST_ASSERT_EQUAL_INT(5, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq6h, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq5h, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq4h, ml[2]);
	TEST_ASSERT_EQUAL_INT(sq6i, ml[3]);
	TEST_ASSERT_EQUAL_INT(sq4i, ml[4]);
	arrfree(ml);
	pc = bhorse;
	ml = attacks_from(&hd, pc, sq4e, black);
	TEST_ASSERT_EQUAL_INT(9, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq5d, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq6c, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq3d, ml[2]);
	TEST_ASSERT_EQUAL_INT(sq2c, ml[3]);
	TEST_ASSERT_EQUAL_INT(sq5f, ml[4]);
	TEST_ASSERT_EQUAL_INT(sq4d, ml[5]);
	TEST_ASSERT_EQUAL_INT(sq5e, ml[6]);
	TEST_ASSERT_EQUAL_INT(sq3e, ml[7]);
	TEST_ASSERT_EQUAL_INT(sq4f, ml[8]);
	arrfree(ml);
	pc = bdragon;
	ml = attacks_from(&hd, pc, sq3f, black);
	TEST_ASSERT_EQUAL_INT(15, arrlen(ml));
	TEST_ASSERT_EQUAL_INT(sq3e, ml[0]);
	TEST_ASSERT_EQUAL_INT(sq3d, ml[1]);
	TEST_ASSERT_EQUAL_INT(sq3c, ml[2]);
	TEST_ASSERT_EQUAL_INT(sq4f, ml[3]);
	TEST_ASSERT_EQUAL_INT(sq5f, ml[4]);
	TEST_ASSERT_EQUAL_INT(sq6f, ml[5]);
	TEST_ASSERT_EQUAL_INT(sq7f, ml[6]);
	TEST_ASSERT_EQUAL_INT(sq8f, ml[7]);
	TEST_ASSERT_EQUAL_INT(sq9f, ml[8]);
	TEST_ASSERT_EQUAL_INT(sq2f, ml[9]);
	TEST_ASSERT_EQUAL_INT(sq1f, ml[10]);
	TEST_ASSERT_EQUAL_INT(sq4e, ml[11]);
	TEST_ASSERT_EQUAL_INT(sq2e, ml[12]);
	TEST_ASSERT_EQUAL_INT(sq4g, ml[13]);
	TEST_ASSERT_EQUAL_INT(sq2g, ml[14]);
}

void test_canmove_without_promotion(void) {
	//bpawn
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5a, bpawn, black));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5b, bpawn, black));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5c, bpawn, black));
	//blance
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5a, blance, black));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5b, blance, black));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5c, blance, black));
	//bknight
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5a, bknight, black));
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5b, bknight, black));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5c, bknight, black));
	//bsilver
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bsilver, black));
	//bbishop
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bbishop, black));
	//brook
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, brook, black));
	//bgold
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bgold, black));
	//bking
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bking, black));
	//bhorse
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bhorse, black));
	//bdragon
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5a, bdragon, black));
	//wpawn
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5i, wpawn, white));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5h, wpawn, white));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5g, wpawn, white));
	//wlance
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5i, wlance, white));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5h, wlance, white));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5g, wlance, white));
	//wknight
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5i, wknight, white));
	TEST_ASSERT_EQUAL_INT(0, canmove_without_promotion(sq5h, wknight, white));
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5g, wknight, white));
	//wsilver
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wsilver, white));
	//wbishop
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wbishop, white));
	//wrook
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wrook, white));
	//wgold
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wgold, white));
	//wking
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wking, white));
	//whorse
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, whorse, white));
	//bdragon
	TEST_ASSERT_EQUAL_INT(1, canmove_without_promotion(sq5i, wdragon, white));
}

void test_can_promote(void) {
	TEST_ASSERT_TRUE(can_promote(black, sq9a));
	TEST_ASSERT_TRUE(can_promote(black, sq8b));
	TEST_ASSERT_TRUE(can_promote(black, sq7c));
	TEST_ASSERT_FALSE(can_promote(black, sq6d));
	TEST_ASSERT_FALSE(can_promote(black, sq5e));
	TEST_ASSERT_FALSE(can_promote(black, sq4f));
	TEST_ASSERT_FALSE(can_promote(black, sq3g));
	TEST_ASSERT_FALSE(can_promote(black, sq2h));
	TEST_ASSERT_FALSE(can_promote(black, sq1i));

	TEST_ASSERT_FALSE(can_promote(white, sq9a));
	TEST_ASSERT_FALSE(can_promote(white, sq8b));
	TEST_ASSERT_FALSE(can_promote(white, sq7c));
	TEST_ASSERT_FALSE(can_promote(white, sq6d));
	TEST_ASSERT_FALSE(can_promote(white, sq5e));
	TEST_ASSERT_FALSE(can_promote(white, sq4f));
	TEST_ASSERT_TRUE(can_promote(white, sq3g));
	TEST_ASSERT_TRUE(can_promote(white, sq2h));
	TEST_ASSERT_TRUE(can_promote(white, sq1i));
}

//ヘルパー関数 move変数のfrom,to,ispmoto,morh,piece,capを取り出し引数と同じならtrueを返す
_Bool cmp_move(int m, int from, int to, int pmoto, int morh, int piece, int cap) {
	_Bool t1 = (to == (m & 0x7f));
	_Bool t2 = (from == ((m >> 7) & 0x7f));
	_Bool t3 = (pmoto == ((m >> 14) & 0x01));
	_Bool t4 = (morh == ((m >> 15) & 0x01));
	_Bool t5 = (piece == ((m >> 16) & 0x1f));
	_Bool t6 = (cap == ((m >> 24) & 0x1f));
	return t1 * t2 * t3 * t4 * t5 * t6;
}

void test_possible_moves(void) {
	/*
	指し手生成関数が完成するまでここはLock
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	set_board(&hd, sfen);
	hd.bd->hb[bpawn] = 1;
	hd.bd->hb[blance] = 1;
	hd.bd->hb[bknight] = 1;
	hd.bd->hb[bsilver] = 1;
	hd.bd->hb[bbishop] = 1;
	hd.bd->hb[brook] = 1;
	hd.bd->hb[bgold] = 1;

	int* ml = possible_moves(&hd);
	TEST_ASSERT_EQUAL_INT(269, arrlen(ml));
	//cmp_move -> from to pmoto morh piece cap
	TEST_ASSERT_TRUE(cmp_move(ml[0], sq1g, sq1f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[1], sq1i, sq1h, 0, 0, blance, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[2], sq2g, sq2f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[3], sq2h, sq3h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[4], sq2h, sq4h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[5], sq2h, sq5h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[6], sq2h, sq6h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[7], sq2h, sq7h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[8], sq2h, sq1h, 0, 0, brook, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[9], sq3g, sq3f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[10], sq3i, sq4h, 0, 0, bsilver, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[11], sq3i, sq3h, 0, 0, bsilver, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[12], sq4g, sq4f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[13], sq4i, sq5h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[14], sq4i, sq4h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[15], sq4i, sq3h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[16], sq5g, sq5f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[17], sq5i, sq6h, 0, 0, bking, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[18], sq5i, sq5h, 0, 0, bking, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[19], sq5i, sq4h, 0, 0, bking, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[20], sq6g, sq6f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[21], sq6i, sq7h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[22], sq6i, sq6h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[23], sq6i, sq5h, 0, 0, bgold, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[24], sq7g, sq7f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[25], sq7i, sq7h, 0, 0, bsilver, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[26], sq7i, sq6h, 0, 0, bsilver, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[27], sq8g, sq8f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[28], sq9g, sq9f, 0, 0, bpawn, empty));
	TEST_ASSERT_TRUE(cmp_move(ml[29], sq9i, sq9h, 0, 0, blance, empty));
	*/
}

void test_is_double_pawn(void) {
	/*
	   9  8  7  6  5  4  3  2  1
	a  l  n  s  g  k  g  s  n  l
	b  .  r  .  .  .  .  .  b  .
	c  p  p  p  p  p  p  p  .  p
	d  .  .  .  .  .  .  .  .  .
	e  .  .  .  .  .  B  .  .  P
	f  .  .  .  .  .  .  R  .  .
	g  .  P  P  P  P  P  P  P  .
	h  L  .  .  .  .  .  .  .  .
	i  .  N  S  G  K  G  S  N  L
	*/
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppp1p/9/5B2P/6R2/1PPPPPPP1/L8/1NSGKGSNL b - 1");
	set_board(&hd, sfen);

	//print_board(&hd);
	TEST_ASSERT_FALSE(is_double_pawn(&hd, sq9e, bpawn));
	TEST_ASSERT_TRUE(is_double_pawn(&hd, sq8e, bpawn));
	TEST_ASSERT_TRUE(is_double_pawn(&hd, sq3e, wpawn));
	TEST_ASSERT_FALSE(is_double_pawn(&hd, sq2e, wpawn));
}

void test_do_thinking(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	new_board(&hd);
	//問題1 do_moveが完成していないのですでに王手がかかっている局面で判定、次はdo_move実装後に問題追加のこと
	strcpy_s(sfen, 128, "ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1");
	set_board(&hd, sfen);
	TEST_ASSERT_EQUAL_INT(0, go(&hd));
}