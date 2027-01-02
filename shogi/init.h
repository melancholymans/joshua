#pragma once

#include <stdio.h>
#include <Windows.h>
#include <immintrin.h>
#include <intrin.h>
#include <stdint.h>


// gameの結果
enum {
	draw = 0,
	black_win = 1,
	white_win = 2,
};

//mbはmain board,hbはhand board,turnはターン
/*
handboard 256bit = 32byte の内訳
index	pc			hb.h	hb.p		hb.h[x].m128i_i8
0 		
1		bpawn		h[0]	p[bpawn]	hb.h[0].m128i_i8[pawn]
2		blance		h[0]	p[blance]	hb.h[0].m128i_i8[lance]
3		bknight		h[0]	p[bknight]	hb.h[0].m128i_i8[knight]
4		bsilver		h[0]	p[bsilver]	hb.h[0].m128i_i8[silver]
5		bbishop		h[0]	p[bbishop]	hb.h[0].m128i_i8[bishop]
6		brook		h[0]	p[brook]	hb.h[0].m128i_i8[rook]
7		bgold		h[0]	p[bgold]	hb.h[0].m128i_i8[gold]
8		
9
10
11
12
13
14
15
16
17		wpawn		h[1]	p[wpawn]	hb.h[1].m128i_i8[pawn]
18		wlance		h[1]	p[wlance]	hb.h[1].m128i_i8[lance]
19		wknight		h[1]	p[wknight]	hb.h[1].m128i_i8[knight]
20		wsilver		h[1]	p[wsilver]	hb.h[1].m128i_i8[silver]
21		wbishop		h[1]	p[wbishop]	hb.h[1].m128i_i8[bishop]
22		wrook		h[1]	p[wrook]	hb.h[1].m128i_i8[rook]
23		wgold		h[1]	p[wgold]	hb.h[1].m128i_i8[gold]
24
25
26
27
28
29
30
31

PC別の持ち駒の数を調べる
b->hb[pc]
↓
b->hb.p[pc]

pt別の持ち駒の数を調べる
b->hbにはない
↓
b->hb[color].m128i_i8[pt]

color別に持ち駒があるか一括で調べる
b->hbにはない
↓
!_mm_testz_si128(hb.h[color], all_one_mask.m)
_mm_testz_si128(a,b)はa,bのAND演算をして結果がゼロなら１を返す。そうでなければゼロを返す
*/

//bitboardの共用体
typedef union {
	__m128i m;
	int64_t p[2];
}bitboard;

//駒台の共用体
typedef union {
	__m128i h[2];
	int8_t p[32];
}handboard;

//コマンドキューの構造体
typedef struct {
	char** buffer;
	int capacity;
	int head;
	int tail;
	int size;
	CRITICAL_SECTION cs;
	CONDITION_VARIABLE cv_not_full;	//キューの空き待ち
	CONDITION_VARIABLE cv_not_empty;	//キューのデータ追加待ち
}comman_queue_t;

//盤を表現する構造体
typedef struct {
	int mb[81];
	handboard hb[32];
	int king_square[2];
	int turn;
	int move_number;
	bitboard bytype_bb[21];
	bitboard bycolor_bb[2];
}board_t;

//局面の情報を表現する構造体
typedef struct StateInfo {
	uint64_t material_key;
	uint64_t pawn_key;
	uint64_t minor_piece_key;
	uint64_t nonpawn_key[2];
	int plies_from_null;
	int continuous_check[2];
	uint64_t board_key;
	uint64_t hand_key;
	//現局面で、手番側に対して王手をしている駒のbitboard
	bitboard checkersBB;
	//自玉に対して(敵駒によって)pinされている駒
	bitboard blockers_for_king[2];
	//自玉に対してpinしている(可能性のある)敵の大駒。
	bitboard pinners[2];
	//自駒の駒種Xによって敵玉が王手となる升のbitboard
	bitboard check_squares[16];
	//この局面で捕獲された駒。先後の区別あり。
	int captured_piece;
	//循環局面であることを示す。
	int repetition;
	//繰り返された回数
	int repetition_times;
	//繰り返しの種類
	int repetition_type;
	//この局面における手番側の持ち駒。優等局面の判定のために必要。
	int hand;
	//この局面での評価関数の駒割
	int material_value;
	char debug[64];
	//前の局面に遡るためのポインタ。
	struct StateInfo* previous;
}StateInfo_t;

//ゲームを表現するための構造体
typedef struct {
	board_t* bd;
	comman_queue_t* ucq;
	FILE* stream;
	char* name;
	char* author;
	char book_file_name[32];
	int hash_size;
	unsigned long ponderhit_receive_time;
	_Bool can_ponder;
	_Bool use_book;
	_Bool is_stop;
	StateInfo_t* st;
}usi_handler_t;


void init_tables(void);
