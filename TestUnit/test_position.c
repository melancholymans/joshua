#include <string.h>
#include "unity.h"

#include "../shogi/position.h"
#include "../shogi/usi.h"
#include "../shogi/bitboard.h"
#include "../shogi/stb_ds.h"
#include "test_position.h"

void test_set_file(void) {
	TEST_ASSERT_EQUAL_INT(0, set_file(0));
	TEST_ASSERT_EQUAL_INT(1, set_file(10));
	TEST_ASSERT_EQUAL_INT(2, set_file(20));
	TEST_ASSERT_EQUAL_INT(3, set_file(30));
	TEST_ASSERT_EQUAL_INT(4, set_file(40));
	TEST_ASSERT_EQUAL_INT(5, set_file(50));
	TEST_ASSERT_EQUAL_INT(6, set_file(60));
	TEST_ASSERT_EQUAL_INT(7, set_file(70));
	TEST_ASSERT_EQUAL_INT(8, set_file(80));
	TEST_ASSERT_EQUAL_INT(8, set_file(72));
	TEST_ASSERT_EQUAL_INT(7, set_file(64));
	TEST_ASSERT_EQUAL_INT(6, set_file(56));
	TEST_ASSERT_EQUAL_INT(5, set_file(48));
	TEST_ASSERT_EQUAL_INT(3, set_file(32));
	TEST_ASSERT_EQUAL_INT(2, set_file(24));
	TEST_ASSERT_EQUAL_INT(1, set_file(16));
	TEST_ASSERT_EQUAL_INT(0, set_file(8));
}

void test_set_rank(void) {
	TEST_ASSERT_EQUAL_INT(0, set_rank(0));
	TEST_ASSERT_EQUAL_INT(1, set_rank(10));
	TEST_ASSERT_EQUAL_INT(2, set_rank(20));
	TEST_ASSERT_EQUAL_INT(3, set_rank(30));
	TEST_ASSERT_EQUAL_INT(4, set_rank(40));
	TEST_ASSERT_EQUAL_INT(5, set_rank(50));
	TEST_ASSERT_EQUAL_INT(6, set_rank(60));
	TEST_ASSERT_EQUAL_INT(7, set_rank(70));
	TEST_ASSERT_EQUAL_INT(8, set_rank(80));
	TEST_ASSERT_EQUAL_INT(0, set_rank(72));
	TEST_ASSERT_EQUAL_INT(1, set_rank(64));
	TEST_ASSERT_EQUAL_INT(2, set_rank(56));
	TEST_ASSERT_EQUAL_INT(3, set_rank(48));
	TEST_ASSERT_EQUAL_INT(5, set_rank(32));
	TEST_ASSERT_EQUAL_INT(6, set_rank(24));
	TEST_ASSERT_EQUAL_INT(7, set_rank(16));
	TEST_ASSERT_EQUAL_INT(8, set_rank(8));
}

bool test_set_square(void) {
	for (int sq = 0; sq < 81; sq++) {
		if (set_square(set_file(sq), set_rank(sq)) != sq) {
			return false;
		}
	}
	return true;
}

void test_movesq_to_usisq(void) {
	char usi_sq[4];
	movesq_to_usisq(sq1a, usi_sq);
	TEST_ASSERT_EQUAL_STRING("1a", usi_sq);
	movesq_to_usisq(sq2b, usi_sq);
	TEST_ASSERT_EQUAL_STRING("2b", usi_sq);
	movesq_to_usisq(sq3c, usi_sq);
	TEST_ASSERT_EQUAL_STRING("3c", usi_sq);
	movesq_to_usisq(sq4d, usi_sq);
	TEST_ASSERT_EQUAL_STRING("4d", usi_sq);
	movesq_to_usisq(sq5e, usi_sq);
	TEST_ASSERT_EQUAL_STRING("5e", usi_sq);
	movesq_to_usisq(sq6f, usi_sq);
	TEST_ASSERT_EQUAL_STRING("6f", usi_sq);
	movesq_to_usisq(sq7g, usi_sq);
	TEST_ASSERT_EQUAL_STRING("7g", usi_sq);
	movesq_to_usisq(sq8h, usi_sq);
	TEST_ASSERT_EQUAL_STRING("8h", usi_sq);
	movesq_to_usisq(sq9i, usi_sq);
	TEST_ASSERT_EQUAL_STRING("9i", usi_sq);
	movesq_to_usisq(sq9a, usi_sq);
	TEST_ASSERT_EQUAL_STRING("9a", usi_sq);
	movesq_to_usisq(sq8b, usi_sq);
	TEST_ASSERT_EQUAL_STRING("8b", usi_sq);
	movesq_to_usisq(sq7c, usi_sq);
	TEST_ASSERT_EQUAL_STRING("7c", usi_sq);
	movesq_to_usisq(sq6d, usi_sq);
	TEST_ASSERT_EQUAL_STRING("6d", usi_sq);
	movesq_to_usisq(sq4f, usi_sq);
	TEST_ASSERT_EQUAL_STRING("4f", usi_sq);
	movesq_to_usisq(sq3g, usi_sq);
	TEST_ASSERT_EQUAL_STRING("3g", usi_sq);
	movesq_to_usisq(sq2h, usi_sq);
	TEST_ASSERT_EQUAL_STRING("2h", usi_sq);
	movesq_to_usisq(sq1i, usi_sq);
	TEST_ASSERT_EQUAL_STRING("1i", usi_sq);
}

void test_new_square_relation_direct(void) {
	int sq1 = sq7b;
	int sq2 = sq2b;
	int sq3 = sq2d;
	int sq4 = sq9i;
	int sq5 = sq7f;
	int sq6 = sq4e;
	TEST_ASSERT_EQUAL_INT(direct_rank, square_relation_direct[sq1][sq2]);
	TEST_ASSERT_EQUAL_INT(direct_misc, square_relation_direct[sq1][sq3]);
	TEST_ASSERT_EQUAL_INT(direct_file, square_relation_direct[sq1][sq5]);
	TEST_ASSERT_EQUAL_INT(direct_file, square_relation_direct[sq2][sq3]);
	TEST_ASSERT_EQUAL_INT(direct_diag_nesw, square_relation_direct[sq2][sq4]);
	TEST_ASSERT_EQUAL_INT(direct_diag_nesw, square_relation_direct[sq4][sq2]);
	TEST_ASSERT_EQUAL_INT(direct_diag_nwse, square_relation_direct[sq1][sq6]);
	TEST_ASSERT_EQUAL_INT(direct_diag_nwse, square_relation_direct[sq6][sq1]);
}

void test_square_relation(void) {
	int sq1 = sq7b;
	int sq2 = sq2b;
	int sq3 = sq2d;
	int sq4 = sq9i;
	int sq5 = sq7f;
	int sq6 = sq4e;
	TEST_ASSERT_EQUAL_INT(direct_rank, square_relation(sq1,sq2));
	TEST_ASSERT_EQUAL_INT(direct_misc, square_relation(sq1, sq3));
	TEST_ASSERT_EQUAL_INT(direct_file, square_relation(sq1,sq5));
	TEST_ASSERT_EQUAL_INT(direct_file, square_relation(sq2,sq3));
	TEST_ASSERT_EQUAL_INT(direct_diag_nesw, square_relation(sq2,sq4));
	TEST_ASSERT_EQUAL_INT(direct_diag_nesw, square_relation(sq4,sq2));
	TEST_ASSERT_EQUAL_INT(direct_diag_nwse, square_relation(sq1,sq6));
	TEST_ASSERT_EQUAL_INT(direct_diag_nwse, square_relation(sq6, sq1));
}

void test_opposite_color(void) {
	int color = black;
	TEST_ASSERT_EQUAL_INT(white, opposite_color(color));
	color = white;
	TEST_ASSERT_EQUAL_INT(black, opposite_color(color));
}

void test_inverse(void) {
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(wpawn+i, inverse(bpawn+i));
	}
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(bpawn + i, inverse(wpawn + i));
	}
}

void test_piece_to_piecetype(void) {
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(pawn + i, piece_to_piecetype(bpawn + i));
	}
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(pawn + i, piece_to_piecetype(wpawn + i));
	}
}

void test_piece_to_color(void) {
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(black, piece_to_color(bpawn+i));
	}
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(white, piece_to_color(wpawn + i));
	}
}

void test_piecetype_to_piece(void) {
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(bpawn + i, piecetype_to_piece(black, pawn + i));
	}
	for (int i = 0; i < 14; i++) {
		TEST_ASSERT_EQUAL_INT(wpawn + i, piecetype_to_piece(white, pawn + i));
	}
}

// lance,bishop,rook,horse,dragonのみを選別する
// 0x60646064 & (1 << (bpawn + i) iは0から13まで変化してpawnからdragonまで変化する
//pawn		0x00
//lance		0x04
//knight	0x00
//silver	0x00
//bishop	0x20
//rook		0x40
//gold		0x00
//king		0x00
//propawn	0x00
//prolance	0x00
//proknight	0x00
//prosilver	0x00
//horse		0x2000
//dragon	0x4000
//or結合    0x6064
void test_is_jump(void) {
	TEST_ASSERT_FALSE(is_jump(bpawn));
	TEST_ASSERT_TRUE(is_jump(blance));
	TEST_ASSERT_FALSE(is_jump(bknight));
	TEST_ASSERT_FALSE(is_jump(bsilver));
	TEST_ASSERT_TRUE(is_jump(bbishop));
	TEST_ASSERT_TRUE(is_jump(brook));
	TEST_ASSERT_FALSE(is_jump(bgold));
	TEST_ASSERT_FALSE(is_jump(bking));
	TEST_ASSERT_FALSE(is_jump(bpropawn));
	TEST_ASSERT_FALSE(is_jump(bprolance));
	TEST_ASSERT_FALSE(is_jump(bproknight));
	TEST_ASSERT_FALSE(is_jump(bprosilver));
	TEST_ASSERT_TRUE(is_jump(bhorse));
	TEST_ASSERT_TRUE(is_jump(bdragon));
	TEST_ASSERT_FALSE(is_jump(wpawn));
	TEST_ASSERT_TRUE(is_jump(wlance));
	TEST_ASSERT_FALSE(is_jump(wknight));
	TEST_ASSERT_FALSE(is_jump(wsilver));
	TEST_ASSERT_TRUE(is_jump(wbishop));
	TEST_ASSERT_TRUE(is_jump(wrook));
	TEST_ASSERT_FALSE(is_jump(wgold));
	TEST_ASSERT_FALSE(is_jump(wking));
	TEST_ASSERT_FALSE(is_jump(wpropawn));
	TEST_ASSERT_FALSE(is_jump(wprolance));
	TEST_ASSERT_FALSE(is_jump(wproknight));
	TEST_ASSERT_FALSE(is_jump(wprosilver));
	TEST_ASSERT_TRUE(is_jump(whorse));
	TEST_ASSERT_TRUE(is_jump(wdragon));
}

// rank1 -> a,rank9 -> i
void test_rank_usi_string(void) {
	for (int r = rank1; r <= rank9; r++) {
		TEST_ASSERT_EQUAL_INT8('a' + r, rank_usi_string(r));
	}
}

// file1 -> 1,file9 -> 9
void test_file_usi_string(void) {
	for (int f = file1; f <= file9; f++) {
		TEST_ASSERT_EQUAL_INT8('1' + f, file_usi_string(f));
	}
}

// square_usi_string_table[81]の初期値が正しいか確認している
void test_square_usi_string(void) {
	for (int sq = sq1a; sq <= sq9i; sq++) {
		char str[8];		
		square_usi_string(sq, str);
		TEST_ASSERT_EQUAL_STRING(str, square_usi_string_table[sq]);
	}
}

// sq1a = 81-1-0=80=sq9i
// sq5c = 81-1-38=sq5g
// sq6b = 81-1-46=sq4h
// sq9i = 81-1-80=sq1a
void test_square_inverse(void) {
	TEST_ASSERT_EQUAL_INT(sq9i, square_inverse(sq1a));
	TEST_ASSERT_EQUAL_INT(sq5g, square_inverse(sq5c));
	TEST_ASSERT_EQUAL_INT(sq4h, square_inverse(sq6b));
	TEST_ASSERT_EQUAL_INT(sq1a, square_inverse(sq9i));
}

// file1 = 9-1-0=8=file9
// file3 = 9-1-2=6=file7
void test_file_inverse(void) {
	TEST_ASSERT_EQUAL_INT(file9, file_inverse(file1));
	TEST_ASSERT_EQUAL_INT(file7, file_inverse(file3));
}

// rank1 = 9-1-0=8=rank9
// rank3 = 9-1-2=6=rank7
void test_rank_inverse(void) {
	TEST_ASSERT_EQUAL_INT(rank9, rank_inverse(rank1));
	TEST_ASSERT_EQUAL_INT(rank7, rank_inverse(rank3));
}

// black駒
// rank1-3 true(white側エリアであれば成れる）
// white駒
// rank7-9 true(white側エリアであれば成れる）
// enemy_mask[2]というbitboardがあり、同じ趣旨であるが今のところ使い分けの判断は保留にしておく(TODO:)
void test_can_promote_area(void) {
	for (int r = rank1; r <= rank9; r++) {
		if (r <= rank3) {
			TEST_ASSERT_EQUAL_INT(true, can_promote_area(black, r));
		}
		else {
			TEST_ASSERT_EQUAL_INT(false, can_promote_area(black, r));
		}
		if (r >= rank7) {
			TEST_ASSERT_EQUAL_INT(true, can_promote_area(white, r));
		}
		else {
			TEST_ASSERT_EQUAL_INT(false, can_promote_area(white, r));
		}
	}
}

// test問題1
// position sfen lnsgkgsnl/9/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL w - 1 moves 5a6b 7g7f 3a3b
// test問題2(コンピュータ将棋2問題1)
// position sfen lR1B3nl/2gp5/ngk1+B5pPp/1s2p2p1/p4S3/1Pp6/P5P1P/LGG6/KN5NL b - 1
// test問題3(コンピュータ将棋2問題46を改変)
// position sfen l2g2ks1/4+P3+L/2p1+S2pn/p2p2+r1p/5+B3/P3S2PP/1PPP+b1P2/1rG2P3/LN2KG1+n b - 1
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

//P : 0 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
//p : 0 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0
//a : ppawn c : plance v : knight i : psilver h : horse d : dragon
void test_set_board(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	sfen[0] = '\0';
	// test問題1
	strcpy_s(sfen, sizeof(sfen), "lnsgkgsnl/9/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	board_t* b = hd.bd;
	TEST_ASSERT_EQUAL_INT(wlance, b->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(wknight, b->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wgold, b->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(wking, b->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(wgold, b->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wknight, b->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(wlance, b->mb[sq1a]);

	for (int sq = sq9b; sq >= sq1b; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	for (int sq = sq9c; sq >= sq1c; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq]);
	}

	for (int sq = sq9d; sq >= sq1d; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	for (int sq = sq9e; sq >= sq1e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	for (int sq = sq9f; sq >= sq1f; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	for (int sq = sq9g; sq >= sq1g; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9h]);
	TEST_ASSERT_EQUAL_INT(bbishop, b->mb[sq8h]);
	for (int sq = sq7h; sq >= sq3h; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(brook, b->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1h]);

	TEST_ASSERT_EQUAL_INT(blance, b->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, b->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(bsilver, b->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bking, b->mb[sq5i]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq4i]);
	TEST_ASSERT_EQUAL_INT(bsilver, b->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bknight, b->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(blance, b->mb[sq1i]);

	//TEST_ASSERT_EQUAL_INT(white, b->turn);	ここでは手番を判断できないのでテストはパス
	TEST_ASSERT_EQUAL_INT(0, b->move_number);
	TEST_ASSERT_EQUAL_INT(sq5i, b->king_square[black]);
	TEST_ASSERT_EQUAL_INT(sq5a, b->king_square[white]);
	
	bitboard bb = b->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	//print_bitboard(bb,__func__);
	bb = b->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, __func__);

	bb = b->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	//print_bitboard(bb, __func__);

	bb = b->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);

	// test問題2
	sfen[0] = '\0';
	strcpy_s(sfen, sizeof(sfen), "lR1B3nl/2gp5/ngk1+BspPp/1s2p2p1/p4S3/1Pp6/P5P1P/LGG6/KN5NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	b = hd.bd;
	TEST_ASSERT_EQUAL_INT(wlance, b->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(brook, b->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(bbishop, b->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wknight, b->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(wlance, b->mb[sq1a]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9b]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq8b]);
	TEST_ASSERT_EQUAL_INT(wgold, b->mb[sq7b]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq6b]);
	for (int sq = sq5b; sq >= sq1b; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(wknight, b->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(wgold, b->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(wking, b->mb[sq7c]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6c]);
	TEST_ASSERT_EQUAL_INT(bhorse, b->mb[sq5c]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq4c]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq3c]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq1c]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq8d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq5d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1d]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq8d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq5d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1d]);

	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq9e]);
	for (int sq = sq8e; sq >= sq5e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bsilver, b->mb[sq4e]);
	for (int sq = sq3e; sq >= sq1e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9f]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq8f]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq7f]);
	for (int sq = sq6f; sq >= sq1f; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq9g]);
	for (int sq = sq8g; sq >= sq4g; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq3g]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq1g]);

	TEST_ASSERT_EQUAL_INT(blance, b->mb[sq9h]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq7h]);
	for (int sq = sq6h; sq >= sq1h; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(bking, b->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, b->mb[sq8i]);
	for (int sq = sq7i; sq >= sq3i; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bknight, b->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(blance, b->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(sq9i, b->king_square[black]);
	TEST_ASSERT_EQUAL_INT(sq7c, b->king_square[white]);

	bb = b->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[horse];
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	//print_bitboard(bb, __func__);
	bb = b->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = b->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));

	bb = b->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq2d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);

	// test問題3
	sfen[0] = '\0';
	strcpy_s(sfen, sizeof(sfen), "l2g2ks1/4+P3+L/2p1+S2pn/p2p2+r1p/5+B3/P3S2PP/1PPP+b1P2/1rG2P3/LN2KG1+n b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	b = hd.bd;
	TEST_ASSERT_EQUAL_INT(wlance, b->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wgold, b->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wking, b->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wsilver, b->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1a]);

	for (int sq = sq9b; sq >= sq6b; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bpropawn, b->mb[sq5b]);
	for (int sq = sq4b; sq >= sq2b; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bprolance, b->mb[sq1b]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq7c]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6c]);
	TEST_ASSERT_EQUAL_INT(bprosilver, b->mb[sq5c]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4c]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3c]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wknight, b->mb[sq1c]);

	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq8d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq6d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq5d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4d]);
	TEST_ASSERT_EQUAL_INT(wdragon, b->mb[sq3d]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(wpawn, b->mb[sq1d]);

	for (int sq = sq9e; sq >= sq5e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bhorse, b->mb[sq4e]);
	for (int sq = sq3e; sq >= sq1e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq9f]);
	for (int sq = sq8f; sq >= sq6f; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(bsilver, b->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4f]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3f]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq1f]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9g]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq8g]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq6g]);
	TEST_ASSERT_EQUAL_INT(whorse, b->mb[sq5g]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq4g]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq3g]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1g]);

	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq9h]);
	TEST_ASSERT_EQUAL_INT(wrook, b->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq7h]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6h]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq5h]);
	TEST_ASSERT_EQUAL_INT(bpawn, b->mb[sq4h]);
	for (int sq = sq3h; sq >= sq1h; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, b->mb[sq]);
	}

	TEST_ASSERT_EQUAL_INT(blance, b->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, b->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bking, b->mb[sq5i]);
	TEST_ASSERT_EQUAL_INT(bgold, b->mb[sq4i]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(wproknight, b->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(empty, b->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(sq5i, b->king_square[black]);
	TEST_ASSERT_EQUAL_INT(sq3a, b->king_square[white]);

	bb = b->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[propawn];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[prolance];
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[proknight];
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[horse];
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[dragon];
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	//print_bitboard(bb, __func__);

	bb = b->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = b->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);

	bb = b->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq9f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, __func__);

	// test問題4 bytype_bb, bycolor_bbのテストのみ
	sfen[0] = '\0';
	strcpy_s(sfen, sizeof(sfen), "7+nl/1+r3+bgk1/2+P+p1gspp/P4p3/4P1PP1/1+l1P5/2+NG1+s2P/1g1+S3+R1/+L2K+B2NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	b = hd.bd;
	bb = b->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	//print_bitboard(bb, "Q4 pawn");
	bb = b->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, "Q4 lance");
	bb = b->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, "Q4 knight");
	bb = b->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	//print_bitboard(bb, "Q4 silver");
	bb = b->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	//print_bitboard(bb, "Q4 gold");
	bb = b->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	bb = b->bytype_bb[propawn];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	//print_bitboard(bb, "Q4 propawn");
	bb = b->bytype_bb[prolance];
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, "Q4 prolance");
	bb = b->bytype_bb[proknight];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	bb = b->bytype_bb[prosilver];
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	bb = b->bytype_bb[horse];
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = b->bytype_bb[dragon];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, "Q4");

	bb = b->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = b->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	
	bb = b->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	//print_bitboard(bb, __func__);
	bb = b->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8f, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	//print_bitboard(bb, __func__);
}

// test問題1
// position sfen ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1
//   9  8  7  6  5  4  3  2  1
//a  l  n  .  .  .  .  s  n  l
//b  .  r  s  .  g  k  g  b  .
//c  .  p  p  .  p  p  .  p  p
//d  .  .  .  .  .  .  p  .  .
//e  p  .  .  .  .  .  .  .  .
//f  .  .  .  .  P  .  .  .  .
//g  P  P  P  .  .  P  P  P  P
//h  L  .  S  p  .  g  K  S  R
//i  .  N  B  .  .  a  .  N  L

//P : 0 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
//p : 0 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0

// test問題2
// position sfen +Ln1+S2snl/1r2gkg2/p1pppp1p+R/6p2/2NP5/2P1PBP2/+nP+b2PGP1/3K5/+l1+l1G1+s2 b - 1
//   9  8  7  6  5  4  3  2  1
//a  C  n  .  I  .  .  s  n  l
//b  .  r  .  .  g  k  g  .  .
//c  p  .  p  p  p  p  .  p  D
//d  .  .  .  .  .  .  p  .  .
//e  .  .  N  P  .  .  .  .  .
//f  .  .  P  .  P  B  P  .  .
//g  v  P  h  .  .  P  G  P  .
//h  .  .  .  K  .  .  .  .  .
//i  c  .  c  .  G  .  i  .  .

void test_attacks_to(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	sfen[0] = '\0';
	// test問題1
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	int sq = sq8a;
	bitboard bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	//print_bitboard(bb, "test_set_state");
	sq = sq3a;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	//print_bitboard(bb, "test_set_state");
	sq = sq2a;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 2a");
	sq = sq1a;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	//print_bitboard(bb, "test_set_state 1a");
	sq = sq7b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	//print_bitboard(bb, "test_set_state 7b");
	sq = sq5b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 5b");
	sq = sq3b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 3b");
	sq = sq2b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	//print_bitboard(bb, "test_set_state 2b");
	sq = sq8c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	//print_bitboard(bb, "test_set_state 8c");
	sq = sq7c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	//print_bitboard(bb, "test_set_state 7c");
	sq = sq5c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 5c");
	sq = sq4c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	//print_bitboard(bb, "test_set_state 4c");
	sq = sq2c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	//print_bitboard(bb, "test_set_state 2c");
	sq = sq1c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	//print_bitboard(bb, "test_set_state 1c");
	sq = sq9e;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	//print_bitboard(bb, "test_set_state 9e");
	sq = sq6h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	//print_bitboard(bb, "test_set_state 6h");
	sq = sq4h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	//print_bitboard(bb, "test_set_state 4h");
	sq = sq4i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	//print_bitboard(bb, "test_set_state 4i");
	sq = sq5f;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 5f");
	sq = sq9g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq9h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	//print_bitboard(bb, "test_set_state 9g");
	sq = sq8g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	//print_bitboard(bb, "test_set_state 8g");
	sq = sq7g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	//print_bitboard(bb, "test_set_state 7g");
	sq = sq4g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	//print_bitboard(bb, "test_set_state 4g");
	sq = sq3g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, "test_set_state 3g");
	sq = sq2g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	//print_bitboard(bb, "test_set_state 2g");
	sq = sq1g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	//print_bitboard(bb, "test_set_state 1g");
	sq = sq9h;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 9h");
	sq = sq7h;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 7h");
	sq = sq3h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	//print_bitboard(bb, "test_set_state 3h");
	sq = sq2h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	//print_bitboard(bb, "test_set_state 2h");
	sq = sq1h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//print_bitboard(bb, "test_set_state 1h");
	sq = sq8i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	//print_bitboard(bb, "test_set_state 8i");
	sq = sq7i;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 7i");
	sq = sq2i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	//print_bitboard(bb, "test_set_state 2i");
	sq = sq1i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	//print_bitboard(bb, "test_set_state 1i");
	// test問題2
	strcpy_s(sfen, sizeof(sfen), "+Ln1+S2snl/1r2gkg2/p1pppp1p+R/6p2/2NP5/2P1PBP2/+nP+b2PGP1/3K5/+l1+l1G1+s2 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	sq = sq8a;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	//print_bitboard(bb, "test_set_state 8a");
	sq = sq3a;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	//print_bitboard(bb, "test_set_state 3a");
	sq = sq1a;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	//print_bitboard(bb, "test_set_state 1a");
	sq = sq8b;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 8b");
	sq = sq5b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 5b");
	sq = sq4b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	//print_bitboard(bb, "test_set_state 4b");
	sq = sq3b;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 3b");
	sq = sq9c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	//print_bitboard(bb, "test_set_state 9c");
	sq = sq7c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	//print_bitboard(bb, "test_set_state 7c");
	sq = sq6c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	//print_bitboard(bb, "test_set_state 6c");
	sq = sq5c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	//print_bitboard(bb, "test_set_state 5c");
	sq = sq4c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	//print_bitboard(bb, "test_set_state 4c");
	sq = sq2c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	//print_bitboard(bb, "test_set_state 2c");
	sq = sq9g;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 9g");
	sq = sq7g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	//print_bitboard(bb, "test_set_state 7g");
	sq = sq9i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	//print_bitboard(bb, "test_set_state 9i");
	sq = sq7i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	//print_bitboard(bb, "test_set_state 7i");
	sq = sq3i;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 3i");
	sq = sq9a;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 9a");
	sq = sq6a;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 6a");
	sq = sq1c;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	//print_bitboard(bb, "test_set_state 1c");
	sq = sq7e;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	//print_bitboard(bb, "test_set_state 7e");
	sq = sq6e;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 6e");
	sq = sq7f;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	//print_bitboard(bb, "test_set_state 7f");
	sq = sq5f;
	bb = attacks_to(&hd, sq);
	//print_bitboard(bb, "test_set_state 5f");
	sq = sq4f;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	//print_bitboard(bb, "test_set_state 4f");
	sq = sq3f;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	//print_bitboard(bb, "test_set_state 3f");
	sq = sq8g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	//print_bitboard(bb, "test_set_state 8g");
	sq = sq4g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	//print_bitboard(bb, "test_set_state 4g");
	sq = sq3g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	//print_bitboard(bb, "test_set_state 3g");
	sq = sq2g;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	//print_bitboard(bb, "test_set_state 2g");
	sq = sq6h;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	//print_bitboard(bb, "test_set_state 6h");
	sq = sq5i;
	bb = attacks_to(&hd, sq);
	TEST_ASSERT_TRUE(is_biton(sq6h, bb));
	//print_bitboard(bb, "test_set_state 5i");
}

// test問題1
// position sfen ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1
//   9  8  7  6  5  4  3  2  1
//a  l  n  .  .  .  .  s  n  l
//b  .  r  s  .  g  k  g  b  .
//c  .  p  p  .  p  p  .  p  p
//d  .  .  .  .  .  .  p  .  .
//e  p  .  .  .  .  .  .  .  .
//f  .  .  .  .  P  .  .  .  .
//g  P  P  P  .  .  P  P  P  P
//h  L  .  S  p  .  g  K  S  R
//i  .  N  B  .  .  a  .  N  L

// test問題2
// position sfen +Ln1+S2snl/1r2gkg2/p1pppp1p+R/6p2/2NP5/2P1PBP2/+nP+b2PGP1/3K5/+l1+l1G1+s2 b - 1
//   9  8  7  6  5  4  3  2  1
//a  C  n  .  I  .  .  s  n  l
//b  .  r  .  .  g  k  g  .  .
//c  p  .  p  p  p  p  .  p  D
//d  .  .  .  .  .  .  p  .  .
//e  .  .  N  P  .  .  .  .  .
//f  .  .  P  .  P  B  P  .  .
//g  v  P  h  .  .  P  G  P  .
//h  .  .  .  K  .  .  .  .  .
//i  c  .  c  .  G  .  i  .  .

// test問題3
// position sfen +Ln1+S2snl/1r2gkg2/p1pppp1p+R/6p2/2NP5/2P1PBP2/+nP+b2PGP1/3K5/+l1+l1G1+s2 b - 1
//   9  8  7  6  5  4  3  2  1
//a  l  n  s  .  .  .  s  n  l
//b  .  r  .  .  .  k  g  .  .
//c  p  p  p  p  p  g  .  p  p
//d  .  .  .  .  .  .  p  .  .
//e  P  N  .  .  .  p  .  N  .
//f  .  P  .  P  .  .  P  .  P
//g  .  .  P  .  P  P  b  P  .
//h  .  .  .  .  .  .  .  r  h
//i  i  .  S  G  K  G  .  .  .

// test問題4
//   9  8  7  6  5  4  3  2  1
//a  l  n  s  .  .  .  s  n  l
//b  .  r  .  .  .  k  g  b  .
//c  p  .  p  p  p  g  p  .  p
//d  .  .  .  .  .  p  .  p  .
//e  .  .  P  .  .  .  .  .  .
//f  P  .  .  .  P  .  .  P  .
//g  .  .  .  P  .  P  P  .  P
//h  L  .  a  .  K  .  G  R  .
//i  .  .  .  s  .  .  S  N  L

// test問題5
//   9  8  7  6  5  4  3  2  1
//a  l  n  .  .  .  .  s  n  l
//b  .  r  .  .  g  k  g  .  .
//c  p  p  .  .  p  p  .  p  p
//d  .  s  .  .  .  .  p  .  P
//e  .  .  .  .  .  .  .  .  .
//f  .  P  .  .  .  .  .  .  .
//g  P  .  a  .  h  P  P  P  N
//h  .  .  .  .  .  K  S  .  R
//i  v  .  P  .  .  G  .  .  L
// test問題6
//   9  8  7  6  5  4  3  2  1
//a  H  n  k  g  . R   .  .  l
//b  .  .  s  S  G  p  c  .  .
//c  p  p  p  p  p  .  .  .  p
//d  .  .  .  .  .  .  .  p  .
//e  .  .  .  .  .  .  p  .  .
//f  .  .  P  .  .  .  .  .  .
//g  P  P  .  P  P  P  S  P  P
//h  .  .  G  K  .  .  .  R  b
//i  L  N  S  .  .  G  .  N  L
// test問題7
//   9  8  7  6  5  4  3  2  1
//a  C  n  I  .  k  .  R  .  .
//b  .  .  .  s  g  .  .  I  .
//c  A  p  p  g  .  .  p  .  V
//d  .  .  .  p  p  .  .  .  .
//e  .  .  .  .  .  p  .  .  p
//f  .  .  P  .  .  .  P  .  .
//g  .  P  S  P  P  P  .  P  P
//h  .  B  G  K  G  .  .  R  .
//i  L  N  .  .  .  .  .  N  L
// test問題8
// 忘れている
// test問題9
//   9  8  7  6  5  4  3  2  1
//a  .  H  s  g  .  k  .  C  .
//b  .  .  r  .  g  s  .  .  l
//c  p  .  .  p  .  p  p  B  .
//d  .  p  .  .  p  .  .  .  p
//e  .  .  p  .  .  .  .  .  .
//f  .  .  P  .  .  .  .  .  .
//g  P  P  .  P  P  P  P  P  P
//h  .  .  G  S  G  .  S  R  .
//i  L  N  .  .  K  .  .  N  L
void test_checker(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	sfen[0] = '\0';
	// test問題1(black)
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bitboard bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	// test問題2(black)
	strcpy_s(sfen, sizeof(sfen), "+Ln1+S2snl/1r2gkg2/p1pppp1p+R/6p2/2NP5/2P1PBP2/+nP+b2PGP1/3K5/+l1+l1G1+s2 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	// test問題3(black)
	strcpy_s(sfen, sizeof(sfen), "lns3snl/1r3kg2/pppppg1pp/6p2/PN3p1N1/1P1P2P1P/2P1PPbP1/7r+b/+s1SGKG3 b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	// test問題4(black)
	strcpy_s(sfen, sizeof(sfen), "lns3snl/1r3kgb1/p1pppgp1p/5p1p1/2P6/P3P2P1/3P1PP1P/L1+p1K1GR1/3s2SNL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	// test問題5(black)
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1r2gkg2/pp2pp1pp/1s4p1P/9/1P7/P1+p1+bPPPN/5KS1R/+n1P2G2L b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	// test問題6(white)
	strcpy_s(sfen, sizeof(sfen), "+Bnkg1R2l/2sSGp+l2/ppppp3p/7p1/6p2/2P6/PP1PPPSPP/2GK3Rb/LNS2G1NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));	
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq6b, bb));
	// test問題7(white)
	strcpy_s(sfen, sizeof(sfen), "+Ln+S1k1R2/3sg2+S1/+Pppg2p1+N/3pp4/5p2p/2P3P2/1PSPPP1PP/1BGKG2R1/LN5NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));	
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	// test問題8(white)
	strcpy_s(sfen, sizeof(sfen), "1n3k1n1/l1gsrg+P2/pppp2p2/4pp2l/P1PP4p/9/1PS1PPP1P/1BGKG1SR1/LN5NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));
	bb = checkers(&hd);
	//print_board(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	// test問題9(white)
	strcpy_s(sfen, sizeof(sfen), "1+Bsg1k1+L1/2r1gs2l/p2p1ppB1/1p2p3p/2p6/2P6/PP1PPPPPP/2GSG1SR1/LN2K2NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	// test問題10(white)
	strcpy_s(sfen, sizeof(sfen), "lGsk1R+P2/3sg2+P+R/p1pp1p2p/1p2p4/2PP2p1P/5P3/PPS1P1P2/1KG1G1S2/LNB4NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));
	bb = checkers(&hd);
	//print_board(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));

}

void test_is_check(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	sfen[0] = '\0';
	// test問題?(black)
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Sp1gKSR/1NB2+p1NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bitboard bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_check(&hd));
	// test問題?(black) no check
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1rs1gkgb1/1pp1pp1pp/6p2/p8/4P4/PPP2PPPP/L1Spg1KSR/1NB2+p1NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_FALSE(is_check(&hd));
	// test問題?(white)
	strcpy_s(sfen, sizeof(sfen), "+Bnkg1R2l/2sSGp+l2/ppppp3p/7p1/6p2/2P6/PP1PPPSPP/2GK3Rb/LNS2G1NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_TRUE(is_check(&hd));
	// test問題?(white) no check
	strcpy_s(sfen, sizeof(sfen), "+Bnkg1R2l/2s1Gp+l2/ppppp3p/7p1/6p2/2P6/PP1PPPSPP/2GK3Rb/LNS2G1NL w - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	(&hd)->bd->turn = white;	//ここで無理やりtrueをwhiteにして,white側kingのcheckersを計算させている
	set_state((&hd));
	bb = checkers(&hd);
	//print_bitboard(bb, __func__);
	TEST_ASSERT_FALSE(is_check(&hd));
}

void test_set_check_info(void) {
// test問題1
//   9  8  7  6  5  4  3  2  1
//a  l  n  .  .  .  .  s  n  l
//b  .  r  s  .  g  k  g  b  .
//c  .  p  p  .  p  p  .  p  p
//d  .  .  .  .  .  .  .  .  .
//e  p  .  .  .  .  P  .  .  .
//f  .  .  .  .  P  n  .  P  .
//g  P  P  P  .  .  s  p  i  P
//h  L  .  S  p  .  g  K  S  R
//i  .  N  B  .  .  .  a  N  L	
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	sfen[0] = '\0';
	strcpy_s(sfen, sizeof(sfen), "ln4snl/1rs1gkgb1/1pp1pp1pp/9/p4P3/4Pn1P1/PPP2sp+sP/L1Sp1gKSR/1NB3+pNL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	hd.bd->turn = white;
	set_check_info(&hd);
	StateInfo_t* si = hd.st;
	bitboard bb = si->check_squares[pawn];
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	bb = si->check_squares[knight];
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = si->check_squares[silver];
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	bb = si->check_squares[gold];
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = si->check_squares[propawn];
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = si->check_squares[prosilver];
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
// test問題2
//	 9  8  7  6  5  4  3  2  1
//a  .  .  .  .  .  .  .  n  l
//b  .  .  .  .  g  k  g  .  .
//c  .  p  p  .  p  p  l  p  p
//d  .  .  .  .  .  .  .  .  .
//e  p  .  .  b  P  P  .  .  .
//f  .  .  .  .  .  .  .  P  .
//g  P  P  P  .  .  .  .  v  P
//h  L  .  S  p  R  .  K  S  R
//i  .  N  B  .  .  .  v  N  L
	strcpy_s(sfen, sizeof(sfen), "7nl/4gkg2/1pp1pplpp/9/p2bPP3/7P1/PPP4+nP/L1SpR1KSR/1NB3+nNL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	//print_board(&hd);
	hd.bd->turn = white;
	set_check_info(&hd);
	si = hd.st;
	bb = si->check_squares[proknight];
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	bb = si->check_squares[prolance];
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = si->check_squares[lance];
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	bb = si->check_squares[bishop];
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	bb = si->check_squares[rook];
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	// test問題3
//	 9  8  7  6  5  4  3  2  1
//a  R  .  .  k  G  .  g  n  l
//b  .  .  .  .  S  r  s  .  .
//c  p  .  N  .  g  p  p  p  p
//d  B  p  p  .  p  .  .  .  .
//e  .  .  .  .  .  .  .  .  .
//f  P  .  .  L  .  .  P  .  .
//g  .  P  P  P  P  P  .  P  P
//h  .  .  .  K  G  .  .  .  .
//i  L  N  .  .  .  .  .  N  L
	strcpy_s(sfen, sizeof(sfen), "R2kG1gnl/4Srs2/p1N1gpppp/Bpp1p4/9/P2L2P2/1PPPPP1PP/3KG4/LN5NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	//print_board(&hd);
	set_check_info(&hd);
	si = hd.st;
	bb = si->check_squares[lance];
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	bb = si->check_squares[knight];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	bb = si->check_squares[silver];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	bb = si->check_squares[gold];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	bb = si->check_squares[bishop];
	TEST_ASSERT_TRUE(is_biton(sq9d, bb));
	bb = si->check_squares[rook];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	// test問題4
//	 9  8  7  6  5  4  3  2  1
//a  .  .  .  A  .  .  g  n  l
//b  .  .  D  k  C  r  s  .  .
//c  p  .  H  P  I  p  p  p  p
//d  .  p  p  .  p  .  .  .  .
//e  .  .  .  .  .  .  .  .  .
//f  .  .  .  .  .  .  P  .  .
//g  .  P  P  .  P  P  .  P  P
//h  .  .  .  K  G  .  .  .  .
//i  L  N  .  .  .  .  .  N  L
	strcpy_s(sfen, sizeof(sfen), "3+P2gnl/2+Rk+Lrs2/p1+BP+Spppp/1pp1p4/9/6P2/1PP1PP1PP/3KG4/LN5NL b - 1");
	new_board(&hd);
	set_board(&hd, sfen);
	//print_board(&hd);
	set_check_info(&hd);
	si = hd.st;
	bb = si->check_squares[pawn];
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	bb = si->check_squares[propawn];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	bb = si->check_squares[prolance];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	bb = si->check_squares[prosilver];
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	bb = si->check_squares[horse];
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	bb = si->check_squares[dragon];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
}

void test_do_move(void) {
	//test_handle_position関数からテストデータ借りた
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[sfen_str_max];
	new_board(&hd);
	sfen[0] = '\0';
	//平手、先手開始、36手まで
	strcpy_s(sfen, sizeof(sfen), "position sfen lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1 moves 2h1h 3a4b 3i2h 7a7b 9g9f 6a5b 5g5f 3c3d 5i4h 4b3c 7i7h 5a4b 9i9h 4b3b 2g2f 2b3a 9h9g 3b2b 9f9e 4a3b 4h5h 1c1d 5h4h 1d1e 5f5e 3d3e 5e5d 5c5d 4i3h 5d5e 7g7f 5e5f 8h4d 4c4d 2h3i B*8d");
	handle(&hd, sfen);
	//この時点で初期局面から36手までさされている
	//bytype_bb
	bitboard bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	bb = hd.bd->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	bb = hd.bd->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = hd.bd->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	bb = hd.bd->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	bb = hd.bd->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	bb = hd.bd->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	bb = hd.bd->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	bb = hd.bd->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	//bycolor_bb
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//king_square
	TEST_ASSERT_EQUAL_INT(sq2b, hd.bd->king_square[white]);
	TEST_ASSERT_EQUAL_INT(sq4h, hd.bd->king_square[black]);
	//checkersBB
	StateInfo_t* st = hd.st;
	bb = st->checkersBB;
	TEST_ASSERT_TRUE(is_biton(sq8d, bb));
	//check_squares
	bb = st->check_squares[pawn];
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	bb = st->check_squares[lance];
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	bb = st->check_squares[knight];
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq1d, bb));
	bb = st->check_squares[silver];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[bishop];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[rook];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	bb = st->check_squares[gold];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[propawn];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[prolance];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[proknight];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[prosilver];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = st->check_squares[horse];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	bb = st->check_squares[dragon];
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	//問題2
	/*
	[0] position 
	[1] sfen 
	[2] lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL 
	[3] b 
	[4] - 
	[5] 1 
	[6] moves 
	[7] 6i7h 
	[8] 3c3d 
	[9] 5i6h 
	[10] 8c8d 
	[11] 8g8f 
	[12] 8d8e 
	[13] 8f8e 
	[14] 8b8e 
	[15] 7g7f 
	[16] P*8f 
	[17] 8h2b+ 
	[18] 3a2b 
	[19] 8i7g 
	[20] 8e8b 
	[21] P*8c 
	[22] 8b8c 
	[23] B*6e 
	[24] 8c8b 
	[25] 6e4c+ 
	[26] 8f8g+ 
	[27] 4c2a 
	[28] 8g7h 
	[29] 7i7h 
	[30] G*3b 
	[31] P*8c 
	[32] 8b8c 
	[33] N*7e 
	[34] 8c8h+ 
	[35] 7e6c 
	[36] 5a4b 
	[37] 6c7a+ 
	[38] 6a7a 
	[39] P*8b 
	[40] N*8f 
	[41] 2a3b 
	[42] 4b3b 
	[43] 8b8a+ 
	[44] 8f7h+ 
	[45] 6h5i 
	[46] P*4f 
	[47] N*4d 
	[48] 3b4c 
	[49] S*3b 
	[50] 4c4d 
	[51] G*4c 
	[52] 4d5e 
	[53] 8a7a 
	[54] 8h7i 
	[55] 5i4h 
	[56] 4f4g+ 
	[57] 4h4g 
	[58] 7i4i 
	[59] G*4h 
	[60] B*5h
	*/
	new_board(&hd);
	sfen[0] = '\0';
	//平手、先手開始、54手まで
	strcpy_s(sfen, sizeof(sfen), "position sfen lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1 moves 6i7h 3c3d 5i6h 8c8d 8g8f 8d8e 8f8e 8b8e 7g7f P*8f 8h2b+ 3a2b 8i7g 8e8b P*8c 8b8c B*6e 8c8b 6e4c+ 8f8g+ 4c2a 8g7h 7i7h G*3b P*8c 8b8c N*7e 8c8h+ 7e6c 5a4b 6c7a+ 6a7a P*8b N*8f 2a3b 4b3b 8b8a+ 8f7h+ 6h5i P*4f N*4d 3b4c S*3b 4c4d G*4c 4d5e 8a7a 8h7i 5i4h 4f4g+ 4h4g 7i4i G*4h B*5h");
	handle(&hd, sfen);
	//この時点で初期局面から54手までさされている
	//bytype_bb
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	bb = hd.bd->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	bb = hd.bd->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = hd.bd->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	bb = hd.bd->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	bb = hd.bd->bytype_bb[propawn];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	bb = hd.bd->bytype_bb[proknight];
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	bb = hd.bd->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	bb = hd.bd->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	bb = hd.bd->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	bb = hd.bd->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	//bycolor_bb
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3d, bb));
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//king_square
	TEST_ASSERT_EQUAL_INT(sq5e, hd.bd->king_square[white]);
	TEST_ASSERT_EQUAL_INT(sq4g, hd.bd->king_square[black]);
	//checkersBB
	st = hd.st;
	bb = st->checkersBB;
	TEST_ASSERT_TRUE(is_biton(sq5h, bb));
	//check_squares
	bb = st->check_squares[pawn];
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = st->check_squares[lance];
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = st->check_squares[knight];
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	bb = st->check_squares[silver];
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	bb = st->check_squares[bishop];
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[rook];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = st->check_squares[gold];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[propawn];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[prolance];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[proknight];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[prosilver];
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	bb = st->check_squares[horse];
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = st->check_squares[dragon];
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq8e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7e, bb));
	TEST_ASSERT_TRUE(is_biton(sq6e, bb));
	TEST_ASSERT_TRUE(is_biton(sq4e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq2e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq6d, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq6f, bb));
	TEST_ASSERT_TRUE(is_biton(sq4f, bb));
}

//undo_move関数をテストするためのヘルプ関数usi_moveを読み込んでint moveを返すテスト用関数
int make_usi_move(usi_handler_t* hd, char* usi_move) {
	int move = 0;
	if (strlen(usi_move) == 4) {
		if (usi_move[1] == '*') {	//打つ手
			if (hd->bd->turn) {
				move = (1 << 15) | ((initial_to_piecetype(usi_move[0]) + 16) << 7) | usisq_to_movesq(usi_move + 2);	//morh:<<15,from(piece):<<7,to 
			}
			else {
				move = (1 << 15) | ((initial_to_piecetype(usi_move[0])) << 7) | usisq_to_movesq(usi_move + 2);	//morh:<<15,from(piece)<<7,to
			}
		}
		else {	//移動手（不成）
			int from = usisq_to_movesq(usi_move);
			int to = usisq_to_movesq(usi_move + 2);
			move = (hd->bd->mb[to]) << 24 | hd->bd->mb[from] << 16 | from << 7 | to;	//cap:<<24,piece:<<16,from:<<7,to
		}
	}
	else {	//成る手
		int from = usisq_to_movesq(usi_move);
		int to = usisq_to_movesq(usi_move + 2);
		move = (hd->bd->mb[to]) << 24 | hd->bd->mb[from] << 16 | 1 << 14 | from << 7 | to;	//cap:<<24,piece:<<16,pmoto:1<<14,from:<<7,to
	}
	return move;
}

void test_undo_move(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	int* ms = NULL;
	char sfen[sfen_str_max];
	char moves[8];
	StateInfo_t st;
	//問題１
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	set_board(&hd, sfen);
	//1
	strcpy_s(&moves, 8, "2g2f");
	int mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//2
	strcpy_s(&moves, 8, "4a3b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//3
	strcpy_s(&moves, 8, "2f2e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//4
	strcpy_s(&moves, 8, "6a5b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//5
	strcpy_s(&moves, 8, "7g7f");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//6
	strcpy_s(&moves, 8, "5a4b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//7
	strcpy_s(&moves, 8, "6i7h");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//8
	strcpy_s(&moves, 8, "7a6b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//9
	strcpy_s(&moves, 8, "7i6h");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//10
	strcpy_s(&moves, 8, "9c9d");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//11
	strcpy_s(&moves, 8, "8h7g");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//12
	strcpy_s(&moves, 8, "8a9c");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//13
	strcpy_s(&moves, 8, "2e2d");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//14
	strcpy_s(&moves, 8, "2c2d");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//15
	strcpy_s(&moves, 8, "2h2d");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//16
	strcpy_s(&moves, 8, "9c8e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//17
	strcpy_s(&moves, 8, "P*2c");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//18
	strcpy_s(&moves, 8, "8e7g+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//19
	strcpy_s(&moves, 8, "8i7g");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//20
	strcpy_s(&moves, 8, "9d9e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//21
	strcpy_s(&moves, 8, "3i3h");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//22
	strcpy_s(&moves, 8, "8b9b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//23
	strcpy_s(&moves, 8, "2c2b+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//24
	strcpy_s(&moves, 8, "3a2b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//25
	strcpy_s(&moves, 8, "2d2f");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//26
	strcpy_s(&moves, 8, "2b2c");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//27
	strcpy_s(&moves, 8, "B*5f");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//28
	strcpy_s(&moves, 8, "P*2e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//29
	strcpy_s(&moves, 8, "2f2e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//30
	strcpy_s(&moves, 8, "P*2d");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//31
	strcpy_s(&moves, 8, "2e8e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//32
	strcpy_s(&moves, 8, "B*2h");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//33
	strcpy_s(&moves, 8, "8e8c+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//34
	strcpy_s(&moves, 8, "2h1i+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//35
	strcpy_s(&moves, 8, "8c8a");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//36
	strcpy_s(&moves, 8, "L*2e");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//37
	strcpy_s(&moves, 8, "8a2a");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//38
	strcpy_s(&moves, 8, "2e2i+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//39
	strcpy_s(&moves, 8, "5f2c+");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//40
	strcpy_s(&moves, 8, "3b2c");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//41
	strcpy_s(&moves, 8, "S*4a");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//42
	strcpy_s(&moves, 8, "N*3a");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//43
	strcpy_s(&moves, 8, "2a3b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//44
	strcpy_s(&moves, 8, "4b5a");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//45
	strcpy_s(&moves, 8, "3b5b");
	mv = make_usi_move(&hd, &moves);
	do_move(&hd, mv, &st, false);
	arrput(ms, mv);
	//ここからundo_moveのテスト
	//45 52竜を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq5b]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bgold]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(44, hd.bd->move_number);
	//44 51王を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq4b]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(43, hd.bd->move_number);
	//43 32竜を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(42, hd.bd->move_number);
	//42 31桂打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[wknight]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(41, hd.bd->move_number);
	//41 41銀打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[bsilver]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(40, hd.bd->move_number);
	//40 同金を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(bhorse, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[wbishop]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(39, hd.bd->move_number);
	//39 23角成を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bsilver]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(38, hd.bd->move_number);
	//38 29香成を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[wlance]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(37, hd.bd->move_number);
	//37 21竜を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[bknight]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(36, hd.bd->move_number);
	//36 25香打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[wlance]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(35, hd.bd->move_number);
	//35 81竜を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(34, hd.bd->move_number);
	//34 19角成を戻す　　　　
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[wlance]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(33, hd.bd->move_number);
	//33 83飛成を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[bpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(32, hd.bd->move_number);
	//32 28角打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[wbishop]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(31, hd.bd->move_number);
	//31 85飛を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(30, hd.bd->move_number);
	//30 24歩打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[wpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(29, hd.bd->move_number);
	//29 同飛を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(28, hd.bd->move_number);
	//28 25歩打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(2, hd.bd->hb[wpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(27, hd.bd->move_number);
	//27 56角打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[bbishop]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(26, hd.bd->move_number);
	//26 23銀を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(25, hd.bd->move_number);
	//25 26飛を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(24, hd.bd->move_number);
	//24 同銀を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(bpropawn, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[wpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(23, hd.bd->move_number);
	//23 22歩成を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bbishop]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(22, hd.bd->move_number);
	//22 92飛を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wrook, hd.bd->mb[sq8b]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(21, hd.bd->move_number);
	//21 38銀を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3h]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(20, hd.bd->move_number);
	//20 95歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9e]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(19, hd.bd->move_number);
	//19 同桂を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(wproknight, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bknight]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(18, hd.bd->move_number);
	//18 77桂成を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[wbishop]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(17, hd.bd->move_number);
	//17 23歩打を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb[bpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(16, hd.bd->move_number);
	//16 85桂を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(15, hd.bd->move_number);
	//15 同飛を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[bpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(14, hd.bd->move_number);
	//14 同歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[wpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(13, hd.bd->move_number);
	//13 24歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(12, hd.bd->move_number);
	//12 93桂を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(11, hd.bd->move_number);
	//11 77角を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(10, hd.bd->move_number);
	//10 94歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(9, hd.bd->move_number);
	//9 68銀を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq6h]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(8, hd.bd->move_number);
	//8 62銀を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq6b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(7, hd.bd->move_number);
	//7 78金を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7h]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(6, hd.bd->move_number);
	//6 42王を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq4b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(5, hd.bd->move_number);
	//5 76歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7f]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(4, hd.bd->move_number);
	//4 52金を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(3, hd.bd->move_number);
	//3 25歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(2, hd.bd->move_number);
	//2 32金を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->move_number);
	//1 26歩を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->move_number);
	//all test
	for (int pt = 0; pt < 25; pt++) {
		TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[pt]);
	}
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq1a]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9b]);
	TEST_ASSERT_EQUAL_INT(wrook, hd.bd->mb[sq8b]);
	for (int sq = sq7b; sq >= sq3b; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq1b]);
	for (int sq = sq9c; sq >= sq1c; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq]);
	}
	for (int sq = sq9d; sq >= sq1d; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq]);
	}
	for (int sq = sq9e; sq >= sq1e; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq]);
	}
	for (int sq = sq9f; sq >= sq1f; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq]);
	}
	for (int sq = sq9g; sq >= sq1g; sq -= 9) {
		TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq]);
	}
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9h]);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq1h]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bking, hd.bd->mb[sq5i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq4i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq1i]);
	//問題2 bytype_bb,bycolor_bb,checkersBBのテストが追加になった
	//test_handle_position関数からテストデータ借りた
	//   9  8  7  6  5  4  3  2  1
	//a  l  n  .  .  .  .  b  n  l
	//b  .  r  s  .  g  .  g  k  .
	//c  p  p  p  p  .  .  s  p  .
	//d  .  b  .  .  .  p  .  .  .
	//e  P  .  .  .  .  .  p  .  p
	//f  .  .  P  .  p  .  .  P  .
	//g  L  P  .  P  .  P  P  .  P
	//h  .  .  S  .  .  K  G  .  R
	//i  .  N  .  G  .  .  S  N  L
	//P : 0 L : 0 N : 0 S : 0 B : 0 R : 0 G : 0
	//p : 1 l : 0 n : 0 s : 0 b : 0 r : 0 g : 0
	/*
	[0] position
	[1] sfen
	[2] lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL
	[3] b
	[4] -
	[5] 1
	[6] moves
	[7] 2h1h
	[8] 3a4b
	[9] 3i2h
	[10] 7a7b
	[11] 9g9f
	[12] 6a5b
	[13] 5g5f
	[14] 3c3d
	[15] 5i4h
	[16] 4b3c
	[17] 7i7h
	[18] 5a4b
	[19] 9i9h
	[20] 4b3b
	[21] 2g2f
	[22] 2b3a
	[23] 9h9g
	[24] 3b2b
	[25] 9f9e
	[26] 4a3b
	[27] 4h5h
	[28] 1c1d
	[29] 5h4h
	[30] 1d1e
	[31] 5f5e
	[32] 3d3e
	[33] 5e5d
	[34] 5c5d
	[35] 4i3h
	[36] 5d5e
	[37] 7g7f
	[38] 5e5f
	[39] 8h4d
	[40] 4c4d
	[41] 2h3i
	[42] B*8d
	*/
	//usi_handler_t hd = new_usi_handler(stdout);
	//char sfen[sfen_str_max];
	ms = NULL;
	new_board(&hd);
	sfen[0] = '\0';
	//平手、先手開始、36手まで
	strcpy_s(sfen, sizeof(sfen), "position sfen lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	handle(&hd, sfen);
	StateInfo_t* newSt;
	//1
	strcpy_s(&moves, 8, "2h1h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//2
	strcpy_s(&moves, 8, "3a4b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//3
	strcpy_s(&moves, 8, "3i2h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//4
	strcpy_s(&moves, 8, "7a7b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//5
	strcpy_s(&moves, 8, "9g9f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//6
	strcpy_s(&moves, 8, "6a5b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//7
	strcpy_s(&moves, 8, "5g5f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//8
	strcpy_s(&moves, 8, "3c3d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//9
	strcpy_s(&moves, 8, "5i4h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//10
	strcpy_s(&moves, 8, "4b3c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//11
	strcpy_s(&moves, 8, "7i7h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//12
	strcpy_s(&moves, 8, "5a4b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//13
	strcpy_s(&moves, 8, "9i9h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//14
	strcpy_s(&moves, 8, "4b3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//15
	strcpy_s(&moves, 8, "2g2f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//16
	strcpy_s(&moves, 8, "2b3a");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//17
	strcpy_s(&moves, 8, "9h9g");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//18
	strcpy_s(&moves, 8, "3b2b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//19
	strcpy_s(&moves, 8, "9f9e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//20
	strcpy_s(&moves, 8, "4a3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//21
	strcpy_s(&moves, 8, "4h5h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//22
	strcpy_s(&moves, 8, "1c1d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//23
	strcpy_s(&moves, 8, "5h4h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//24
	strcpy_s(&moves, 8, "1d1e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//25
	strcpy_s(&moves, 8, "5f5e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//26
	strcpy_s(&moves, 8, "3d3e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//27
	strcpy_s(&moves, 8, "5e5d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//28
	strcpy_s(&moves, 8, "5c5d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//29
	strcpy_s(&moves, 8, "4i3h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//30
	strcpy_s(&moves, 8, "5d5e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//31
	strcpy_s(&moves, 8, "7g7f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//32
	strcpy_s(&moves, 8, "5e5f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//33
	strcpy_s(&moves, 8, "8h4d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//34
	strcpy_s(&moves, 8, "4c4d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//35
	strcpy_s(&moves, 8, "2h3i");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	//36
	strcpy_s(&moves, 8, "B*8d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	do_move(&hd, mv, newSt, false);
	arrput(ms, mv);
	print_board(&hd);
	//注意: undo_moveするたびにhd->stにつながれているstateinfoはfreeされないままメモリリークされる
	//本来であればundo_moveの中でfreeするべきだが、テストコードなので無視する
	//36 B*8dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//print_board(&hd);
	//print_bitboard(hd.bd->bytype_bb[ALL_PIECE], __func__);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8d]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(36, hd.bd->move_number);
	bitboard bb = hd.bd->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	bb = hd.bd->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	bb = hd.bd->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	bb = hd.bd->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	bb = hd.bd->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = hd.bd->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq5b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4d, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq4h, bb));
	TEST_ASSERT_TRUE(is_biton(sq3h, bb));
	TEST_ASSERT_TRUE(is_biton(sq1h, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	//king_square
	TEST_ASSERT_EQUAL_INT(sq2b, hd.bd->king_square[white]);
	TEST_ASSERT_EQUAL_INT(sq4h, hd.bd->king_square[black]);
	//35 2h3iを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//print_board(&hd);
	//print_bitboard(hd.bd->bytype_bb[ALL_PIECE], __func__);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(35, hd.bd->move_number);
	bb = hd.bd->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq7b, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_FALSE(is_biton(sq3i, bb));
	//34 4c4dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq4d]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq4c]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(34, hd.bd->move_number);
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9e, bb));
	TEST_ASSERT_TRUE(is_biton(sq3e, bb));
	TEST_ASSERT_TRUE(is_biton(sq1e, bb));
	TEST_ASSERT_TRUE(is_biton(sq7f, bb));
	TEST_ASSERT_TRUE(is_biton(sq5f, bb));
	TEST_ASSERT_TRUE(is_biton(sq2f, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_FALSE(is_biton(sq4d, bb));
	//33 8h4dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq4d]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(33, hd.bd->move_number);
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_FALSE(is_biton(sq4d, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_FALSE(is_biton(sq4d, bb));
	//32 5e5fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq5e]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(32, hd.bd->move_number);
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_FALSE(is_biton(sq5f, bb));
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq5e, bb));
	TEST_ASSERT_FALSE(is_biton(sq5f, bb));
	//31 7g7fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7f]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(31, hd.bd->move_number);
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_FALSE(is_biton(sq7f, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_FALSE(is_biton(sq7f, bb));
	//30 5d5eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//29 4i3hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//28 5c5dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//27 5e5dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//26 3d3eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//25 5f5eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//24 1d1eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//23 5h4hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq5h, hd.bd->king_square[black]);
	//22 1c1dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//21 4h5hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq4h, hd.bd->king_square[black]);
	//20 4a3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//19 9f9eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//18 3b2bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq3b, hd.bd->king_square[white]);
	//17 9h9gを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//16 2b3aを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//15 2g2fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//14 4b3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq4b, hd.bd->king_square[white]);
	//13 9i9hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//12 5a4bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq5a, hd.bd->king_square[white]);
	//11 7i7hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//10 4b3cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//9 5i4hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(sq5i, hd.bd->king_square[black]);
	//8 3c3dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//7 5g5fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//6 6a5bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//5 9g9fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//4 7a7bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//3 3i2hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//2 3a4bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//1 2h1hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq1a]);
	TEST_ASSERT_EQUAL_INT(wrook, hd.bd->mb[sq8b]);
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq7c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq6c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq5c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq4c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq3c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq1c]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bking, hd.bd->mb[sq5i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq4i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq9g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq8g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq6g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq5g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq4g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq3g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq1g]);
	for (int i = 0; i < 25; i++){
		TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[i]);
	}
	TEST_ASSERT_EQUAL_INT(1, hd.bd->move_number);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->turn);
	bb = hd.bd->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	bb = hd.bd->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	bb = hd.bd->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	bb = hd.bd->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	bb = hd.bd->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	TEST_ASSERT_EQUAL_INT(sq5a, hd.bd->king_square[white]);
	TEST_ASSERT_EQUAL_INT(sq5i, hd.bd->king_square[black]);
	//問題3 bytype_bb,bycolor_bb,checkersBBのテストが追加になった
	//do_moveの前にgives_check関数を追加してdo_move関数内で王手を検出できるか確認する
	//test_do_move問題2からテストデータ借りた
	/*
	[0] position
	[1] sfen
	[2] lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL
	[3] b
	[4] -
	[5] 1
	[6] moves
	6i7h	1
	3c3d	2
	5i6h	3
	8c8d	4
	8g8f	5
	8d8e	6
	8f8e	7
	8b8e	8
	7g7f	9
	P*8f	10
	8h2b+	11
	3a2b	12
	8i7g	13
	8e8b	14
	P*8c	15
	8b8c	16
	B*6e	17
	8c8b	18
	6e4c+	19
	8f8g+	20
	4c2a	21
	8g7h	22
	7i7h	23
	G*3b	24
	P*8c	25
	8b8c	26
	N*7e	27
	8c8h+	28
	7e6c	29
	5a4b	30
	6c7a+	31
	6a7a	32
	P*8b	33
	N*8f	34
	2a3b	35
	4b3b	36
	8b8a+	37
	8f7h+	38
	6h5i	39
	P*4f	40
	N*4d	41	
	3b4c	42
	S*3b	43
	4c4d	44
	G*4c	45
	4d5e	46
	8a7a	47
	8h7i	48
	5i4h	49
	4f4g+	50
	4h4g	51
	7i4i	52
	G*4h	53
	B*5h	54	
	*/	
	ms = NULL;
	new_board(&hd);
	sfen[0] = '\0';
	//平手、先手開始、54手まで
	strcpy_s(sfen, sizeof(sfen), "position sfen lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	handle(&hd, sfen);
	//1
	strcpy_s(&moves, 8, "6i7h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	_Bool gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//2
	strcpy_s(&moves, 8, "3c3d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//3
	strcpy_s(&moves, 8, "5i6h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//4
	strcpy_s(&moves, 8, "8c8d");
	mv = make_usi_move(&hd, &moves);		
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//5
	strcpy_s(&moves, 8, "8g8f");	
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//6
	strcpy_s(&moves, 8, "8d8e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//7
	strcpy_s(&moves, 8, "8f8e");	
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//8
	strcpy_s(&moves, 8, "8b8e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//9
	strcpy_s(&moves, 8, "7g7f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//10
	strcpy_s(&moves, 8, "P*8f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//11
	strcpy_s(&moves, 8, "8h2b+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//12
	strcpy_s(&moves, 8, "3a2b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//13
	strcpy_s(&moves, 8, "8i7g");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//14
	strcpy_s(&moves, 8, "8e8b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//15
	strcpy_s(&moves, 8, "P*8c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//16
	strcpy_s(&moves, 8, "8b8c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//17
	strcpy_s(&moves, 8, "B*6e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//18
	strcpy_s(&moves, 8, "8c8b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//19
	strcpy_s(&moves, 8, "6e4c+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//20
	strcpy_s(&moves, 8, "8f8g+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//21
	strcpy_s(&moves, 8, "4c2a");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//22	whiteの王手
	strcpy_s(&moves, 8, "8g7h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//23
	strcpy_s(&moves, 8, "7i7h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//24
	strcpy_s(&moves, 8, "G*3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//25
	strcpy_s(&moves, 8, "P*8c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//26
	strcpy_s(&moves, 8, "8b8c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//27
	strcpy_s(&moves, 8, "N*7e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//28
	strcpy_s(&moves, 8, "8c8h+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//29	blackの王手
	strcpy_s(&moves, 8, "7e6c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//30
	strcpy_s(&moves, 8, "5a4b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//31
	strcpy_s(&moves, 8, "6c7a+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//32
	strcpy_s(&moves, 8, "6a7a");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//33
	strcpy_s(&moves, 8, "P*8b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//34
	strcpy_s(&moves, 8, "N*8f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);	
	//35	blackの王手
	strcpy_s(&moves, 8, "2a3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//36
	strcpy_s(&moves, 8, "4b3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//37
	strcpy_s(&moves, 8, "8b8a+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//38	whiteの王手
	strcpy_s(&moves, 8, "8f7h+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//39
	strcpy_s(&moves, 8, "6h5i");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//40
	strcpy_s(&moves, 8, "P*4f");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//41	blackの王手
	strcpy_s(&moves, 8, "N*4d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//42
	strcpy_s(&moves, 8, "3b4c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//43	blackの王手
	strcpy_s(&moves, 8, "S*3b");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//44
	strcpy_s(&moves, 8, "4c4d");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//45	blackの王手
	strcpy_s(&moves, 8, "G*4c");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//46
	strcpy_s(&moves, 8, "4d5e");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//47
	strcpy_s(&moves, 8, "8a7a");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//48	whiteの王手
	strcpy_s(&moves, 8, "8h7i");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//49
	strcpy_s(&moves, 8, "5i4h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//50	whiteの王手
	strcpy_s(&moves, 8, "4f4g+");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//51
	strcpy_s(&moves, 8, "4h4g");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//52	whiteの王手
	strcpy_s(&moves, 8, "7i4i");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//53
	strcpy_s(&moves, 8, "G*4h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_FALSE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//54	whiteの王手
	strcpy_s(&moves, 8, "B*5h");
	mv = make_usi_move(&hd, &moves);
	newSt = calloc(1, sizeof(StateInfo_t));
	gc = gives_check(&hd, mv);
	TEST_ASSERT_TRUE(gc);
	do_move(&hd, mv, newSt, gc);
	arrput(ms, mv);
	//54 B*5hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//53 G*4hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//52 7i4iを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//51 4h4gを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//50 4f4g+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//49 5i4hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//48 8h7iを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//47 8a7aを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//46 4d5eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//45 G*4cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//44 4c4dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//43 S*3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//42 3b4cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//41 N*4dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//40 P*4fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//39 6h5iを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//38 8f7h+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//37 8b8a+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//36 4b3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//35 2a3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//34 N*8fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//33 P*8bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//32 6a7aを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//31 6c7a+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//30 5a4bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//29 7e6cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//28 8c8h+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//27 N*7eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//26 8b8cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//25 P*8cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//24 G*3bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//23 7i7hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//22 8g7hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//21 4c2aを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//20 8f8g+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//19 6e4c+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//18 8c8bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//17 B*6eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//16 8b8cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//15 P*8cを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//14 8e8bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//13 8i7gを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//12 3a2bを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//11 8h2b+を戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//10 P*8fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//9 7g7fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//8 8b8eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//7 8f8eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//6 8d8eを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//5 8g8fを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//4 8c8dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//3 5i6hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//2 3c3dを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	//1 6i7hを戻す
	mv = arrpop(ms);
	undo_move(&hd, mv);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq9a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq1a]);
	TEST_ASSERT_EQUAL_INT(wrook, hd.bd->mb[sq8b]);
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq7c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq6c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq5c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq4c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq3c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq1c]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq9i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bking, hd.bd->mb[sq5i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq4i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(blance, hd.bd->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq9g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq8g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq6g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq5g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq4g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq3g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq1g]);
	for (int i = 0; i < 25; i++) {
		TEST_ASSERT_EQUAL_INT(0, hd.bd->hb[i]);
	}
	TEST_ASSERT_EQUAL_INT(1, hd.bd->move_number);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->turn);
	bb = hd.bd->bytype_bb[ALL_PIECE];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[pawn];
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	bb = hd.bd->bytype_bb[lance];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	bb = hd.bd->bytype_bb[knight];
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	bb = hd.bd->bytype_bb[silver];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	bb = hd.bd->bytype_bb[bishop];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	bb = hd.bd->bytype_bb[rook];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bytype_bb[gold];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bytype_bb[king];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[GOLDS];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	bb = hd.bd->bytype_bb[HDK];
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[BISHOP_HORSE];
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	bb = hd.bd->bytype_bb[ROOK_DRAGON];
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	bb = hd.bd->bytype_bb[SILVER_HDK];
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bytype_bb[GOLDS_HDK];
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	bb = hd.bd->bycolor_bb[white];
	TEST_ASSERT_TRUE(is_biton(sq9a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8a, bb));
	TEST_ASSERT_TRUE(is_biton(sq7a, bb));
	TEST_ASSERT_TRUE(is_biton(sq6a, bb));
	TEST_ASSERT_TRUE(is_biton(sq5a, bb));
	TEST_ASSERT_TRUE(is_biton(sq4a, bb));
	TEST_ASSERT_TRUE(is_biton(sq3a, bb));
	TEST_ASSERT_TRUE(is_biton(sq2a, bb));
	TEST_ASSERT_TRUE(is_biton(sq1a, bb));
	TEST_ASSERT_TRUE(is_biton(sq8b, bb));
	TEST_ASSERT_TRUE(is_biton(sq2b, bb));
	TEST_ASSERT_TRUE(is_biton(sq9c, bb));
	TEST_ASSERT_TRUE(is_biton(sq8c, bb));
	TEST_ASSERT_TRUE(is_biton(sq7c, bb));
	TEST_ASSERT_TRUE(is_biton(sq6c, bb));
	TEST_ASSERT_TRUE(is_biton(sq5c, bb));
	TEST_ASSERT_TRUE(is_biton(sq4c, bb));
	TEST_ASSERT_TRUE(is_biton(sq3c, bb));
	TEST_ASSERT_TRUE(is_biton(sq2c, bb));
	TEST_ASSERT_TRUE(is_biton(sq1c, bb));
	bb = hd.bd->bycolor_bb[black];
	TEST_ASSERT_TRUE(is_biton(sq9g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8g, bb));
	TEST_ASSERT_TRUE(is_biton(sq7g, bb));
	TEST_ASSERT_TRUE(is_biton(sq6g, bb));
	TEST_ASSERT_TRUE(is_biton(sq5g, bb));
	TEST_ASSERT_TRUE(is_biton(sq4g, bb));
	TEST_ASSERT_TRUE(is_biton(sq3g, bb));
	TEST_ASSERT_TRUE(is_biton(sq2g, bb));
	TEST_ASSERT_TRUE(is_biton(sq1g, bb));
	TEST_ASSERT_TRUE(is_biton(sq8h, bb));
	TEST_ASSERT_TRUE(is_biton(sq2h, bb));
	TEST_ASSERT_TRUE(is_biton(sq9i, bb));
	TEST_ASSERT_TRUE(is_biton(sq8i, bb));
	TEST_ASSERT_TRUE(is_biton(sq7i, bb));
	TEST_ASSERT_TRUE(is_biton(sq6i, bb));
	TEST_ASSERT_TRUE(is_biton(sq5i, bb));
	TEST_ASSERT_TRUE(is_biton(sq4i, bb));
	TEST_ASSERT_TRUE(is_biton(sq3i, bb));
	TEST_ASSERT_TRUE(is_biton(sq2i, bb));
	TEST_ASSERT_TRUE(is_biton(sq1i, bb));
	TEST_ASSERT_EQUAL_INT(sq5a, hd.bd->king_square[white]);
	TEST_ASSERT_EQUAL_INT(sq5i, hd.bd->king_square[black]);
}

void test_print_board(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	new_board(&hd);
	char sfen[128];
	sfen[0] = '\0';	
	strcpy_s(sfen, sizeof(sfen), "l2g2ks1/4+P3+L/2p1+S2pn/p2p2+r1p/5+B3/P3S2PP/1PPP+b1P2/1rG2P3/LN2KG1+n b - 1");
	set_board(&hd, sfen);
	//print_board(&hd);
	return;
}