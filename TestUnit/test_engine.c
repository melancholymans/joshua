#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "unity.h"

#include "../shogi/bitboard.h"
#include "../shogi/position.h"
#include "../shogi/usi.h"
#include "../shogi/engine.h"
#include "../shogi/stb_ds.h"
#include "test_engine.h"

void test_handbitboard(void) {
	handboard hb;
	for (int i = 0; i < 32; i++) {
		hb.p[i] = 0;
	}
	hb.p[bpawn] = 1;
	hb.p[wsilver] = 0;
	//printf("%d\n", !_mm_testz_si128(hb.h[black], all_one_mask.m));
	//printf("%d\n", !_mm_testz_si128(hb.h[white], all_one_mask.m));
	hb.p[wsilver] = 1;
	//printf("%d\n", !_mm_testz_si128(hb.h[black], all_one_mask.m));
	//printf("%d\n", !_mm_testz_si128(hb.h[white], all_one_mask.m));
	hb.p[bpawn] += 3;
	for (int i = 1; i < 24; i++) {
		//printf("%d: count: %d\n", i, hb.p[i]);
	}
	hb.p[bpawn] = 1;
	hb.p[blance] = 2;
	hb.p[bknight] = 3;
	hb.p[bsilver] = 4;
	hb.p[bbishop] = 5;
	hb.p[brook] = 6;
	hb.p[bgold] = 7;
	hb.p[wpawn] = 8;
	hb.p[wlance] = 9;
	hb.p[wknight] = 10;
	hb.p[wsilver] = 11;
	hb.p[wbishop] = 12;
	hb.p[wrook] = 13;
	hb.p[wgold] = 14;

	//printf("h[0]%d\n",hb.h[0].m128i_i8[pawn]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[lance]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[knight]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[silver]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[bishop]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[rook]);
	//printf("h[0]%d\n", hb.h[0].m128i_i8[gold]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[pawn]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[lance]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[knight]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[silver]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[bishop]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[rook]);
	//printf("h[1]%d\n", hb.h[1].m128i_i8[gold]);
	bitboard left = set_bitboard(0x4020100804020100, 0x0000000000020100);
	//print_bitboard(left, __func__);
	//black
	bitboard pawns = set_bitboard(0x402000040001020, 0x2040);
	//print_bitboard(pawns, __func__);
	bitboard t;
	t.m	= _mm_sub_epi64(left.m,pawns.m);
	//print_bitboard(t, __func__);
	t.m = _mm_srli_epi64(_mm_and_si128(t.m, left.m),7);
	bitboard s;
	s.m = _mm_xor_si128(left.m, _mm_sub_epi64(left.m , t.m));
	//print_bitboard(s, __func__);
	//white
	pawns = set_bitboard(0x200800020200820, 0x1020);
	//print_bitboard(pawns, __func__);
	t.m = _mm_sub_epi64(left.m, pawns.m);
	//print_bitboard(t, __func__);
	t.m = _mm_srli_epi64(_mm_and_si128(t.m, left.m), 8);
	s.m = _mm_andnot_si128(left.m, _mm_sub_epi64(left.m, t.m));
	//print_bitboard(s, __func__);
}

void test_move_chop(void) {
	int move;
	move = sq7b | sq6a << 7 | 1 << 14 | 0 << 15 | bbishop << 16 | wgold<< 24;	//6a7b bbishop pmoto cap wgold
	int to, from, ispmoto, morh, piece, cap;
	move_chop(move, &to, &from, &ispmoto, &morh, &piece, &cap);
	TEST_ASSERT_EQUAL_INT(sq7b, to);
	TEST_ASSERT_EQUAL_INT(sq6a, from);
	TEST_ASSERT_EQUAL_INT(1, ispmoto);
	TEST_ASSERT_EQUAL_INT(0, morh);
	TEST_ASSERT_EQUAL_INT(bbishop, piece);
	TEST_ASSERT_EQUAL_INT(wgold, cap);
}

void test_strip_pmoto(void) {
	TEST_ASSERT_EQUAL_INT(bpawn, strip_pmoto(bpawn));
	TEST_ASSERT_EQUAL_INT(blance, strip_pmoto(blance));
	TEST_ASSERT_EQUAL_INT(bknight, strip_pmoto(bknight));
	TEST_ASSERT_EQUAL_INT(bsilver, strip_pmoto(bsilver));
	TEST_ASSERT_EQUAL_INT(bbishop, strip_pmoto(bbishop));
	TEST_ASSERT_EQUAL_INT(brook, strip_pmoto(brook));
	TEST_ASSERT_EQUAL_INT(bgold, strip_pmoto(bgold));
	TEST_ASSERT_EQUAL_INT(bking, strip_pmoto(bking));
	TEST_ASSERT_EQUAL_INT(bpawn, strip_pmoto(bpropawn));
	TEST_ASSERT_EQUAL_INT(blance, strip_pmoto(bprolance));
	TEST_ASSERT_EQUAL_INT(bknight, strip_pmoto(bproknight));
	TEST_ASSERT_EQUAL_INT(bsilver, strip_pmoto(bprosilver));
	TEST_ASSERT_EQUAL_INT(bbishop, strip_pmoto(bhorse));
	TEST_ASSERT_EQUAL_INT(brook, strip_pmoto(bdragon));
	TEST_ASSERT_EQUAL_INT(wpawn, strip_pmoto(wpawn));
	TEST_ASSERT_EQUAL_INT(wlance, strip_pmoto(wlance));
	TEST_ASSERT_EQUAL_INT(wknight, strip_pmoto(wknight));
	TEST_ASSERT_EQUAL_INT(wsilver, strip_pmoto(wsilver));
	TEST_ASSERT_EQUAL_INT(wbishop, strip_pmoto(wbishop));
	TEST_ASSERT_EQUAL_INT(wrook, strip_pmoto(wrook));
	TEST_ASSERT_EQUAL_INT(wgold, strip_pmoto(wgold));
	TEST_ASSERT_EQUAL_INT(wking, strip_pmoto(wking));
	TEST_ASSERT_EQUAL_INT(wpawn, strip_pmoto(wpropawn));
	TEST_ASSERT_EQUAL_INT(wlance, strip_pmoto(wprolance));
	TEST_ASSERT_EQUAL_INT(wknight, strip_pmoto(wproknight));
	TEST_ASSERT_EQUAL_INT(wsilver, strip_pmoto(wprosilver));
	TEST_ASSERT_EQUAL_INT(wbishop, strip_pmoto(whorse));
	TEST_ASSERT_EQUAL_INT(wrook, strip_pmoto(wdragon));
}

void test_usisq_to_movesq(void) {
	char usi_sq[8] = "2g2f";
	TEST_ASSERT_EQUAL_INT(sq2g, usisq_to_movesq(usi_sq));	//"2g"
	TEST_ASSERT_EQUAL_INT(sq2f, usisq_to_movesq(usi_sq+2));	//"2f"
	strcpy_s(usi_sq, sizeof(usi_sq), "4a3b");
	TEST_ASSERT_EQUAL_INT(sq4a, usisq_to_movesq(usi_sq));	//"4a"
	TEST_ASSERT_EQUAL_INT(sq3b, usisq_to_movesq(usi_sq+2));	//"3b"
	strcpy_s(usi_sq, sizeof(usi_sq), "2c2d");
	TEST_ASSERT_EQUAL_INT(sq2c, usisq_to_movesq(usi_sq));
	TEST_ASSERT_EQUAL_INT(sq2d, usisq_to_movesq(usi_sq+2));
	strcpy_s(usi_sq, sizeof(usi_sq), "4b5a");
	TEST_ASSERT_EQUAL_INT(sq4b, usisq_to_movesq(usi_sq));
	TEST_ASSERT_EQUAL_INT(sq5a, usisq_to_movesq(usi_sq+2));
}

void test_initial_to_piecetype(void) {
	char p = 'P';
	TEST_ASSERT_EQUAL_INT(pawn, initial_to_piecetype(p));
	p = 'L';
	TEST_ASSERT_EQUAL_INT(lance, initial_to_piecetype(p));
	p = 'N';
	TEST_ASSERT_EQUAL_INT(knight, initial_to_piecetype(p));
	p = 'S';
	TEST_ASSERT_EQUAL_INT(silver, initial_to_piecetype(p));
	p = 'B';
	TEST_ASSERT_EQUAL_INT(bishop, initial_to_piecetype(p));
	p = 'R';
	TEST_ASSERT_EQUAL_INT(rook, initial_to_piecetype(p));
	p = 'G';
	TEST_ASSERT_EQUAL_INT(gold, initial_to_piecetype(p));
	//p = 'K';
	//TEST_ASSERT_EQUAL_INT(gold, initial_to_piecetype(p));
	//[ERROR] F:\joshua\shogi\move.c:122: Array out of bounds
}

void test_whitepieceto_bloackpiece() {
	//cap bpiece->wpiece
	TEST_ASSERT_EQUAL_INT(wpawn, bpawn ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wlance, blance ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wknight, bknight ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wsilver, bsilver ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wbishop, bbishop ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wrook, brook ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wgold, bgold ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wking, bking ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wpropawn, bpropawn ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wprolance, bprolance ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wproknight, bproknight ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wprosilver, bprosilver ^ 0x10);
	TEST_ASSERT_EQUAL_INT(whorse, bhorse ^ 0x10);
	TEST_ASSERT_EQUAL_INT(wdragon, bdragon ^ 0x10);
	//cap wpiece->bpiece
	TEST_ASSERT_EQUAL_INT(bpawn, wpawn ^ 0x10);
	TEST_ASSERT_EQUAL_INT(blance, wlance ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bknight, wknight ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bsilver, wsilver ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bbishop, wbishop ^ 0x10);
	TEST_ASSERT_EQUAL_INT(brook, wrook ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bgold, wgold ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bking, wking ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bpropawn, wpropawn ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bprolance, wprolance ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bproknight, wproknight ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bprosilver, wprosilver ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bhorse, whorse ^ 0x10);
	TEST_ASSERT_EQUAL_INT(bdragon, wdragon ^ 0x10);
}

//do_usi_move‚ÌƒeƒXƒgA‹Ç–Ê‚ð—^‚¦‚ÄsfeŒ`Ž®‚ÌŽw‚µŽè•¶Žš—ñ‚ð—^‚¦‚ÄAŽÀÛ‚É‹Ç–Ê‚ª³‚µ‚­XV‚³‚ê‚Ä‚¢‚é‚©Šm”F‚·‚é
void test_usi_to_move() {
	/*
	 ƒeƒXƒgŠû•ˆ
	 26•à 2g2f 32‹à 4a3b  25•à 2f2e 52‹à 6a5b  76•à 7g7f  42‰¤ 5a4b  78‹à 6i7h  62‹â 7a6b  68‹â 7i6h
	 94•à 9c9d 77Šp 8h7g  93Œj 8a9c 24•à 2e2d  “¯•à 2c2d  “¯”ò 2h2d  85Œj 9c8e  23•à‘Å P*2c  77Œj¬ 8e7g+
	 “¯Œj 8i7g  95•à 9d9e  38‹â 3i3h  92”ò 8b9b  22•à¬ 2c2b+  “¯‹â 3a2b  26”ò 2d2f  23‹â 2b2c  56Šp‘Å B*5f
	 25•à‘Å P*2e  “¯”ò 2f2e  24•à‘Å P*2d  85”ò 2e8e  28Šp‘Å B*2h  83”ò¬ 8e8c+  19Šp¬ 2h1i+  81—³ 8c8a
	 25‘Å L*2e  21—³ 8a2a  29¬ 2e2i+  23Šp¬ 5f2c+  “¯‹à 3b2c  41‹â‘Å S*4a  31Œj‘Å N*3a  32—³ 2a3b
	 51‰¤ 4b5a  52—³ 3b5b  “Š—¹
	 position startpos moves 2g2f 4a3b 2f2e 6a5b 7g7f 5a4b 6i7h 7a6b 7i6h 9c9d 8h7g 8a9c 2e2d 2c2d 2h2d 9c8e P*2c 8e7g+ 8i7g 9d9e 3i3h 8b9b 2c2b+ 3a2b 2d2f 2b2c B*5f P*2e 2f2e P*2d 2e8e B*2h 8e8c+ 2h1i+ 8c8a L*2e 8a2a 2e2i+ 5f2c+ 3b2c S*4a N*3a 2a3b 4b5a 3b5b
	*/
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	char moves[8];
	StateInfo_t st;
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	set_board(&hd, sfen);
	strcpy_s(&moves,8, "2g2f");
	int m = usi_to_move(&hd, &moves);
	do_move(&hd, m,&st,false);
	TEST_ASSERT_EQUAL_INT(empty,hd.bd->mb[sq2g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->move_number);
	strcpy_s(&moves,8, "4a3b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(2, hd.bd->move_number);
	strcpy_s(&moves,8, "2f2e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(3, hd.bd->move_number);
	strcpy_s(&moves, 8, "6a5b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq6a]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq5b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(4, hd.bd->move_number);
	strcpy_s(&moves, 8, "7g7f");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq7f]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(5, hd.bd->move_number);
	strcpy_s(&moves, 8, "5a4b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq4b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(6, hd.bd->move_number);
	strcpy_s(&moves, 8, "6i7h");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq6i]);
	TEST_ASSERT_EQUAL_INT(bgold, hd.bd->mb[sq7h]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(7, hd.bd->move_number);
	strcpy_s(&moves, 8, "7a6b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq6b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(8, hd.bd->move_number);
	strcpy_s(&moves, 8, "7i6h");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq7i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq6h]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(9, hd.bd->move_number);
	strcpy_s(&moves, 8, "9c9d");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(10, hd.bd->move_number);
	strcpy_s(&moves, 8, "8h7g");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8h]);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(11, hd.bd->move_number);
	strcpy_s(&moves, 8, "8a9c");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(12, hd.bd->move_number);
	strcpy_s(&moves, 8, "2e2d");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(13, hd.bd->move_number);
	strcpy_s(&moves, 8, "2c2d");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wpawn]);	
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(14, hd.bd->move_number);
	strcpy_s(&moves, 8, "2h2d");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[bpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(15, hd.bd->move_number);
	strcpy_s(&moves, 8, "9c8e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9c]);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(16, hd.bd->move_number);
	strcpy_s(&moves, 8, "P*2c");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(bpawn, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[bpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(17, hd.bd->move_number);
	strcpy_s(&moves, 8, "8e7g+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(wproknight, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wbishop]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(18, hd.bd->move_number);
	strcpy_s(&moves, 8, "8i7g");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8i]);
	TEST_ASSERT_EQUAL_INT(bknight, hd.bd->mb[sq7g]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[bknight]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(19, hd.bd->move_number);
	strcpy_s(&moves, 8, "9d9e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq9d]);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq9e]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(20, hd.bd->move_number);
	strcpy_s(&moves, 8, "3i3h");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3i]);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq3h]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(21, hd.bd->move_number);
	strcpy_s(&moves, 8, "8b9b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8b]);
	TEST_ASSERT_EQUAL_INT(wrook, hd.bd->mb[sq9b]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(22, hd.bd->move_number);
	strcpy_s(&moves, 8, "2c2b+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(bpropawn, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[bbishop]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(23, hd.bd->move_number);
	strcpy_s(&moves, 8, "3a2b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(2, hd.bd->hb->p[wpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(24, hd.bd->move_number);
	strcpy_s(&moves, 8, "2d2f");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(25, hd.bd->move_number);
	strcpy_s(&moves, 8, "2b2c");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2b]);
	TEST_ASSERT_EQUAL_INT(wsilver, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(26, hd.bd->move_number);
	strcpy_s(&moves, 8, "B*5f");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(bbishop, hd.bd->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[bbishop]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(27, hd.bd->move_number);
	strcpy_s(&moves, 8, "P*2e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(28, hd.bd->move_number);
	strcpy_s(&moves, 8, "2f2e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2f]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[bpawn]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(29, hd.bd->move_number);
	strcpy_s(&moves, 8, "P*2d");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(wpawn, hd.bd->mb[sq2d]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[wpawn]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(30, hd.bd->move_number);
	strcpy_s(&moves, 8, "2e8e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(brook, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(31, hd.bd->move_number);
	strcpy_s(&moves, 8, "B*2h");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(wbishop, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[wbishop]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(32, hd.bd->move_number);
	strcpy_s(&moves, 8, "8e8c+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8e]);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(33, hd.bd->move_number);
	strcpy_s(&moves, 8, "2h1i+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2h]);
	TEST_ASSERT_EQUAL_INT(whorse, hd.bd->mb[sq1i]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wlance]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(34, hd.bd->move_number);
	strcpy_s(&moves, 8, "8c8a");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8c]);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(35, hd.bd->move_number);
	strcpy_s(&moves, 8, "L*2e");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(wlance, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[wlance]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(36, hd.bd->move_number);
	strcpy_s(&moves, 8, "8a2a");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq8a]);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(2, hd.bd->hb->p[bknight]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(37, hd.bd->move_number);
	strcpy_s(&moves, 8, "2e2i+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2e]);
	TEST_ASSERT_EQUAL_INT(wprolance, hd.bd->mb[sq2i]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wknight]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(38, hd.bd->move_number);
	strcpy_s(&moves, 8, "5f2c+");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq5f]);
	TEST_ASSERT_EQUAL_INT(bhorse, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[bsilver]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(39, hd.bd->move_number);
	strcpy_s(&moves, 8, "3b2c");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(wgold, hd.bd->mb[sq2c]);
	TEST_ASSERT_EQUAL_INT(1, hd.bd->hb->p[wbishop]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(40, hd.bd->move_number);
	strcpy_s(&moves, 8, "S*4a");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(bsilver, hd.bd->mb[sq4a]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[bsilver]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(41, hd.bd->move_number);
	strcpy_s(&moves, 8, "N*3a");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(wknight, hd.bd->mb[sq3a]);
	TEST_ASSERT_EQUAL_INT(0, hd.bd->hb->p[wknight]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(42, hd.bd->move_number);
	strcpy_s(&moves, 8, "2a3b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq2a]);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(43, hd.bd->move_number);
	strcpy_s(&moves, 8, "4b5a");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq4b]);
	TEST_ASSERT_EQUAL_INT(wking, hd.bd->mb[sq5a]);
	TEST_ASSERT_EQUAL_INT(black, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(44, hd.bd->move_number);
	strcpy_s(&moves, 8, "3b5b");
	m = usi_to_move(&hd, &moves);
	do_move(&hd, m, &st, false);
	TEST_ASSERT_EQUAL_INT(empty, hd.bd->mb[sq3b]);
	TEST_ASSERT_EQUAL_INT(bdragon, hd.bd->mb[sq5b]);
	TEST_ASSERT_EQUAL_INT(white, hd.bd->turn);
	TEST_ASSERT_EQUAL_INT(45, hd.bd->move_number);
}

void test_move_to_usi(void) {
	char str[8];
	//1
	move_to_usi(67470, &str);
	TEST_ASSERT_EQUAL_STRING("2g2f", &str);
	//2
	move_to_usi(1510803, &str);
	TEST_ASSERT_EQUAL_STRING("4a3b", &str);
	//3
	move_to_usi(1805, &str);
	TEST_ASSERT_EQUAL_STRING("2f2e", &str);
	//4
	move_to_usi(1513125, &str);
	TEST_ASSERT_EQUAL_STRING("6a5b", &str);
	//5
	move_to_usi(73275, &str);
	TEST_ASSERT_EQUAL_STRING("7g7f", &str);
	//6
	move_to_usi(1577500, &str);
	TEST_ASSERT_EQUAL_STRING("5a4b", &str);
	//7
	move_to_usi(465597, &str);
	TEST_ASSERT_EQUAL_STRING("6i7h", &str);
	//8
	move_to_usi(1317678, &str);
	TEST_ASSERT_EQUAL_STRING("7a6b", &str);
	//9
	move_to_usi(270132, &str);
	TEST_ASSERT_EQUAL_STRING("7i6h", &str);
	//10
	move_to_usi(1123659, &str);
	TEST_ASSERT_EQUAL_STRING("9c9d", &str);
	//11
	move_to_usi(336700, &str);
	TEST_ASSERT_EQUAL_STRING("8h7g", &str);
	//12
	move_to_usi(1253322, &str);
	TEST_ASSERT_EQUAL_STRING("8a9c", &str);
	//13
	move_to_usi(1676, &str);
	TEST_ASSERT_EQUAL_STRING("2e2d", &str);
	//14
	move_to_usi(1115532, &str);
	TEST_ASSERT_EQUAL_STRING("2c2d", &str);
	//15
	move_to_usi(285607948, &str);
	TEST_ASSERT_EQUAL_STRING("2h2d", &str);
	//16
	move_to_usi(1254723, &str);
	TEST_ASSERT_EQUAL_STRING("9c8e", &str);
	//17
	move_to_usi(34955, &str);
	TEST_ASSERT_EQUAL_STRING("P*2c", &str);
	//18
	move_to_usi(85156284, &str);
	TEST_ASSERT_EQUAL_STRING("8e7g+", &str);
	//19
	move_to_usi(453190588, &str);
	TEST_ASSERT_EQUAL_STRING("8i7g", &str);
	//20
	move_to_usi(1123788, &str);
	TEST_ASSERT_EQUAL_STRING("9d9e", &str);
	//21
	move_to_usi(265497, &str);
	TEST_ASSERT_EQUAL_STRING("3i3h", &str);
	//22
	move_to_usi(1450057, &str);
	TEST_ASSERT_EQUAL_STRING("8b9b", &str);
	//23
	move_to_usi(353453450, &str);
	TEST_ASSERT_EQUAL_STRING("2c2b+", &str);
	//24
	move_to_usi(420743434, &str);
	TEST_ASSERT_EQUAL_STRING("3a2b", &str);
	//25
	move_to_usi(394766, &str);
	TEST_ASSERT_EQUAL_STRING("2d2f", &str);
	//26
	move_to_usi(1312011, &str);
	TEST_ASSERT_EQUAL_STRING("2b2c", &str);
	//27
	move_to_usi(35497, &str);
	TEST_ASSERT_EQUAL_STRING("B*5f", &str);
	//28
	move_to_usi(32909, &str);
	TEST_ASSERT_EQUAL_STRING("P*2e", &str);
	//29
	move_to_usi(17172237, &str);
	TEST_ASSERT_EQUAL_STRING("2f2e", &str);
	//30
	move_to_usi(32908, &str);
	TEST_ASSERT_EQUAL_STRING("P*2d", &str);
}

void test_piece_color(void) {
	for (int pc = bpawn; pc <= bdragon; pc++) {
		TEST_ASSERT_EQUAL_INT(black, (pc & 0x10) >> 4);
	}
	for (int pc = wpawn; pc <= wdragon; pc++) {
		TEST_ASSERT_EQUAL_INT(white, (pc & 0x10) >> 4);
	}
}

void test_go(void) {
	usi_handler_t hd = new_usi_handler(stdout);
	char sfen[128];
	StateInfo_t st;
	int from, to, pmoto, morh, piece, cap;
	char usi_move[8];
	new_board(&hd);
	strcpy_s(sfen, 128, "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1");
	set_board(&hd, sfen);

	int m = go(&hd);
	move_chop(m, &to, &from, &pmoto, &morh, &piece, &cap);
	move_to_usi(m, usi_move);
	//printf("%s with:%c\n", usi_move, piece_symbol[piece]);
	do_move(&hd, m, &st, false);
	//print_board(&hd);

	usi_to_move(&hd, "8c8d");
	//print_board(&hd);

	m = go(&hd);
	move_chop(m, &to, &from, &pmoto, &morh, &piece, &cap);
	move_to_usi(m, usi_move);
	//printf("%s with:%c\n", usi_move, piece_symbol[piece]);
	do_move(&hd, m, &st, false);
	//print_board(&hd);
}

