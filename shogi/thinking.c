#include <stdbool.h>

#include "stb_ds.h"

#include "init.h"
#include "bitboard.h"
#include "position.h"
#include "thinking.h"

//move_listのメモリ確保と初期化
move_list_t* new_move_list() {
	move_list_t* ml = malloc(sizeof(move_list_t));
	ml->mv = NULL;
	arrsetcap(ml->mv, 600);
	return ml;
}

//合法手（簡略版）生成
int do_thinking(usi_handler_t* hd) {
	int best_move = 0;
	int gt = general;	
	if (is_check(hd)) {	//王手がかかっていれば王手回避生成をよぶ
		gt = evasions;
	}
	move_list_t* pml = new_move_list();
	move_picker(hd, pml, gt);
	int len = arrlen(pml->mv);
	if (len <= 0) {
		return best_move;
	}
	srand((unsigned)time(NULL));
	best_move = pml->mv[rand() % len];
	arrfree(pml->mv);
	free(pml);
	return best_move;
}

//指し手の種類をgen_typeで指定する。
void move_picker(usi_handler_t* hd, move_list_t* pml, int gen_type) {
	//盤上の駒移動による指し手
	switch (gen_type) {
		case checks:
			return gen_checks_moves(hd, pml);
		case evasions:
			return gen_evasion_moves(hd, pml);
		case general:
			return gen_general(hd, pml);
	}
}

//一般的な指し手生成
void gen_general(usi_handler_t* hd, move_list_t* pml) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	int them = opposite_color(us);
	bitboard target;
	int target_type = all_target;
	switch (target_type) {
	case quiets:	//捕獲しない指し手 = 移動先の座標は駒のない座標
		target = empties(hd);
		break;
	case captures:	//捕獲する指し手 = 移動先の升は敵駒のある座標
		target = bd->bycolor_bb[them];
		break;
	case quiets_pro_minus:	//捕獲しない指し手 - 歩の成る指し手 = 移動先の座標は駒のない升 - 敵陣(歩のときのみ)となっているがコード上はcapturesと同じになっている。意図がわからない、そのうち削除かも
		target = empties(hd);
		break;
	case captures_pro_plus:	// 捕獲 + 歩の成る指し手 = 移動先の升は敵駒のある升 + 敵陣(歩のときのみ) と説明しているがコード上は捕獲する手と同じになっている。、意図がわからない、そのうち削除かも
		target = bd->bycolor_bb[them];
		break;
	case all_target:	//すべて = 移動先の座標は自駒のない座標（空き座標+敵駒のいる座標）
		target = all_possible(hd, us);
		break;
	default:
		target = all_one_mask;
		break;
	}
	int* ml = pml->mv;
	ml = generate_pawn_moves(hd, ml, target);
	ml = generate_lns_moves(hd, ml, lance, target);
	ml = generate_lns_moves(hd, ml, knight, target);
	ml = generate_lns_moves(hd, ml, silver, target);
	ml = generate_br_moves(hd, ml, target);
	ml = generate_ghdk_moves(hd, ml, target);
	//駒打ちによる指し手
	if (target_type == quiets || target_type == quiets_pro_minus || target_type == non_evasions || target_type == all_target) {
		ml = generate_drop_moves(hd, ml, empties(hd));
	}
	pml->mv = ml;
	return;
}

//pawnの移動する指し手生成
int* generate_pawn_moves(usi_handler_t* hd, int* ml, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	bitboard bb;
	bb.m = _mm_and_si128(bd->bytype_bb[pawn].m, bd->bycolor_bb[us].m);
	bitboard target2;
	if(us== black) {
		target2.m = _mm_and_si128(_mm_srli_epi64(bb.m, 1),target.m);
	}
	else {
		target2.m = _mm_and_si128(_mm_slli_epi64(bb.m, 1), target.m);;
	}
	for (; !(_mm_testz_si128(target2.m, all_one_mask.m));) {	//target2に1が立っている限りループ
		int to = first_one_from(&target2);
		int from = to + (us == black ? 1 : -1);
		if (can_promote(us, to)) {	//成る移動
			int move = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
			arrput(ml, move);
		}
		else {	//不成の移動
			int move = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
			arrput(ml, move);
		}
	}
	return ml;
}

//lance,knight,silver,bishop,rook,golds,horse,dragon,kingのように複数の移動先を決める関数
int* make_move_target(usi_handler_t* hd,int from, int pt,bitboard target, int* ml) {
	/*
	lanceで不成で移動する手を生成する手の時in_front_mask[color][rank]の設定に関する説明
	 lanceが移動可能(black)      　　　　　不成で移動可能　                                   lanceが不成で移動可能なエリア
	a   1                                0                                                 0      
	b   1                                1                                                 1     
	c   1                                1                                                 1
	d   1                                1                                                 1
	e   1                                1                                                 1
	f   1                                1                                                 1
	g   1                                1                                                 1
	h   1                                1                                                 1
	i   sq
	sq=lanceがいる場所
	blackが不成で移動可能なmaskがちょうどin_front_mask[white][rank1]
	whiteが不成で移動可能なmaskがちょうどin_front_mask[black][rank9]
	*/
	board_t* bd = hd->bd;
	bitboard target2;
	int us = bd->turn;
	int to;
	int mv;
	switch (pt) {
	case lance:
		//敵エリアで成る指し手
		target2.m = _mm_and_si128(target.m, enemy_mask[us].m);
		for (; !(_mm_testz_si128(target2.m, all_one_mask.m));) {
			to = first_one_from(&target2);
			mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
			arrput(ml, mv);
		}
		//不成で移動する指し手
		if (us == black) {
			target.m = _mm_and_si128(target.m, in_front_mask[white][rank1].m);
		}
		else {
			target.m = _mm_and_si128(target.m, in_front_mask[black][rank9].m);
		}
		for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {
			to = first_one_from(&target);
			mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
			arrput(ml, mv);
		}
		break;
	case knight:
		for (; !(_mm_testz_si128(target.m, all_one_mask.m));){
			to = first_one_from(&target);
			if (can_promote(us, to)) {	//成れるエリアであれば成る手を生成する
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
				arrput(ml, mv);
			}
			if ((us == black && set_rank(to) >= rank3) || (us == white && set_rank(to) <= rank7)) {	//1,2段（8,9段）以外であれば不成も生成する
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
				arrput(ml, mv);
			}
		}
		break;
	case silver:
		if (is_biton(from, enemy_mask[us])) {	//from座標が敵陣内であれば成れる,不成も可
			for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {
				to = first_one_from(&target);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
				arrput(ml, mv);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
				arrput(ml, mv);
			}
		}
		else {
			target2.m = _mm_and_si128(target.m, enemy_mask[us].m);	//target2はsilverの移動座標toが敵エリアと重なっているbitboardである
			for (; !(_mm_testz_si128(target2.m, all_one_mask.m));) {	//silverの移動先が敵エリアでの動き
				to = first_one_from(&target2);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
				arrput(ml, mv);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
				arrput(ml, mv);
			}
			target.m = _mm_and_si128(target.m, _mm_andnot_si128(enemy_mask[us].m, all_one_mask.m));
			for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {	//silverの移動先が敵エリア以外での動き
				to = first_one_from(&target);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
				arrput(ml, mv);
			}
		}
		break;
	case bishop:
	case rook:
		if (can_promote(us, from)) {	//移動元が敵陣内であれば成る一択
			for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {	
				to = first_one_from(&target);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
				arrput(ml, mv);
			}
		}
		else {	//敵陣外からの移動なら、移動先to座標で判定する
			target2.m = _mm_and_si128(target.m, enemy_mask[us].m);
			for (; !(_mm_testz_si128(target2.m, all_one_mask.m));) {
				to = first_one_from(&target2);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | 1 << 14 | from << 7 | to;
				arrput(ml, mv);
			}
			target.m = _mm_and_si128(target.m, _mm_andnot_si128(enemy_mask[us].m, all_one_mask.m));
			for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {	
				to = first_one_from(&target);
				mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
				arrput(ml, mv);
			}
		}
		break;
	case gold:
	case propawn:
	case prolance:
	case proknight:
	case prosilver:
	case horse:
	case dragon:
	case king:
		for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {
			to = first_one_from(&target);
			mv = bd->mb[to] << 24 | bd->mb[from] << 16 | from << 7 | to;
			arrput(ml, mv);
		}
	}
	return ml;
}

//移動する指し手を生成（香車、桂馬、銀将）これから成る可能性がある駒
int* generate_lns_moves(usi_handler_t* hd, int* ml, int pt, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	bitboard bb,occ;
	bb.m = _mm_and_si128(bd->bytype_bb[pt].m, bd->bycolor_bb[us].m);
	occ = bd->bytype_bb[ALL_PIECE];
	for (; !(_mm_testz_si128(bb.m, all_one_mask.m));) {
		int from = first_one_from(&bb);
		bitboard target2;
		if (pt == lance) {
			target2 = lance_attack(us, from, occ);
		}
		else if(pt==knight){
			target2 = knight_attack_mask[us][from];
		}else{
			target2 = silver_attack_mask[us][from];
		}
		target2.m = _mm_and_si128(target2.m, target.m);
		ml = make_move_target(hd,from, pt,target2, ml);
	}
	return ml;
}

//移動する指し手を生成（飛車、角行）
int* generate_br_moves(usi_handler_t* hd, int* ml, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	int mv;
	bitboard bishop_bb,rook_bb, target2,occ;
	bishop_bb.m = _mm_and_si128(bd->bytype_bb[bishop].m, bd->bycolor_bb[us].m);
	rook_bb.m = _mm_and_si128(bd->bytype_bb[rook].m, bd->bycolor_bb[us].m);
	occ = bd->bytype_bb[ALL_PIECE];
	for (; !(_mm_testz_si128(bishop_bb.m, all_one_mask.m));) {
		int from = first_one_from(&bishop_bb);
		target2.m = _mm_and_si128(bishop_attack(from, occ).m, target.m);
		ml = make_move_target(hd, from, bishop, target2, ml);
	}
	for (; !(_mm_testz_si128(rook_bb.m, all_one_mask.m));) {
		int from = first_one_from(&rook_bb);
		target2.m = _mm_and_si128(rook_attack(from, occ).m, target.m);
		ml = make_move_target(hd, from, rook, target2, ml);
	}
	return ml;
}

//移動する指し手を生成（金、金相当、馬、竜、王 成る可能性のない駒）
int* generate_ghdk_moves(usi_handler_t* hd, int* ml, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	int mv;
	bitboard golds_bb, horse_bb, dragon_bb, king_bb,target2, occ;
	occ = bd->bytype_bb[ALL_PIECE];
	golds_bb = all_zero_mask;
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[gold].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[propawn].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[prolance].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[proknight].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[prosilver].m);
	golds_bb.m = _mm_and_si128(golds_bb.m, bd->bycolor_bb[us].m);
	horse_bb.m = _mm_and_si128(bd->bytype_bb[horse].m, bd->bycolor_bb[us].m);
	dragon_bb.m = _mm_and_si128(bd->bytype_bb[dragon].m, bd->bycolor_bb[us].m);
	king_bb.m = _mm_and_si128(bd->bytype_bb[king].m, bd->bycolor_bb[us].m);
	for (; !(_mm_testz_si128(golds_bb.m, all_one_mask.m));) {
		int from = first_one_from(&golds_bb);
		target2.m = _mm_and_si128(gold_attack_mask[us][from].m, target.m);
		ml = make_move_target(hd, from, gold, target2, ml);
	}
	for (; !(_mm_testz_si128(horse_bb.m, all_one_mask.m));) {
		int from = first_one_from(&horse_bb);
		target2.m = _mm_and_si128(horse_attack(from,occ).m, target.m);
		ml = make_move_target(hd, from, horse, target2, ml);
	}
	for (; !(_mm_testz_si128(dragon_bb.m, all_one_mask.m));) {
		int from = first_one_from(&dragon_bb);
		target2.m = _mm_and_si128(dragon_attack(from, occ).m, target.m);
		ml = make_move_target(hd, from, dragon, target2, ml);
	}
	for (; !(_mm_testz_si128(king_bb.m, all_one_mask.m));) {
		int from = first_one_from(&king_bb);
		target2.m = _mm_and_si128(king_attack_mask[from].m, target.m);
		ml = make_move_target(hd, from, king, target2, ml);
	}
	return ml;
}

//移動する指し手を生成（金、金相当、馬、竜 成る可能性のない駒）上のgenerate_ghdk_moves関数から王を除いた関数、gen_evasion_moves関数でのみ使用
int* generate_ghd_moves(usi_handler_t* hd, int* ml, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	int mv;
	bitboard golds_bb, horse_bb, dragon_bb, target2, occ;
	occ = bd->bytype_bb[ALL_PIECE];
	golds_bb = all_zero_mask;
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[gold].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[propawn].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[prolance].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[proknight].m);
	golds_bb.m = _mm_or_si128(golds_bb.m, bd->bytype_bb[prosilver].m);
	golds_bb.m = _mm_and_si128(golds_bb.m, bd->bycolor_bb[us].m);
	horse_bb.m = _mm_and_si128(bd->bytype_bb[horse].m, bd->bycolor_bb[us].m);
	dragon_bb.m = _mm_and_si128(bd->bytype_bb[dragon].m, bd->bycolor_bb[us].m);
	for (; !(_mm_testz_si128(golds_bb.m, all_one_mask.m));) {
		int from = first_one_from(&golds_bb);
		target2.m = _mm_and_si128(gold_attack_mask[us][from].m, target.m);
		ml = make_move_target(hd, from, gold, target2, ml);
	}
	for (; !(_mm_testz_si128(horse_bb.m, all_one_mask.m));) {
		int from = first_one_from(&horse_bb);
		target2.m = _mm_and_si128(horse_attack(from, occ).m, target.m);
		ml = make_move_target(hd, from, horse, target2, ml);
	}
	for (; !(_mm_testz_si128(dragon_bb.m, all_one_mask.m));) {
		int from = first_one_from(&dragon_bb);
		target2.m = _mm_and_si128(dragon_attack(from, occ).m, target.m);
		ml = make_move_target(hd, from, dragon, target2, ml);
	}
	return ml;
}


//2歩にならない筋が１になっているbitboardを返す。引数のpawnsは手番側に歩の位置bitboard
bitboard pawn_drop_mask(int c,bitboard pawns) {
/*
rank = rank_mask[rank9]
bitboard pawns = set_bitboard(0x402000040001020, 0x2040);
	9  8  7  6  5  4  3  2  1	5筋と３筋が空いている(歩か打てる)
a   .  .  .  .  .  .  .  .  .
b   .  .  .  .  .  .  .  .  .
c   .  .  .  .  .  .  .  .  .
d   .  .  .  .  .  X  .  X  .
e   X  .  X  X  .  .  .  .  .
f   .  .  .  .  .  .  .  .  X
g   .  X  .  .  .  .  .  .  .
h   .  .  .  .  .  .  .  .  .
i   .  .  .  .  .  .  .  .  .
bitboard t.m = _mm_sub_epi64(rank.m,pawns.m);
t.m = _mm_srli_epi64(_mm_and_si128(t.m, left.m),7);
s.m = _mm_xor_si128(left.m, _mm_sub_epi64(left.m , t.m));
このsがblack側の答えとなる
	9  8  7  6  5  4  3  2  1 ５筋と3筋に1段目を除いて１が立っている
a   .  .  .  .  .  .  .  .  .
b   .  .  .  .  X  .  X  .  .
c   .  .  .  .  X  .  X  .  .
d   .  .  .  .  X  .  X  .  .
e   .  .  .  .  X  .  X  .  .
f   .  .  .  .  X  .  X  .  .
g   .  .  .  .  X  .  X  .  .
h   .  .  .  .  X  .  X  .  .
i   .  .  .  .  X  .  X  .  .
次にwhite側は少し違うが手順は同じ
pawns = set_bitboard(0x200800020200820, 0x1020);
	9  8  7  6  5  4  3  2  1	5筋だけ空いている
a   .  .  .  .  .  .  .  .  .
b   .  .  .  .  .  .  .  .  .
c   .  .  .  X  .  X  .  X  .
d   X  .  X  .  .  .  X  .  .
e   .  .  .  .  .  .  .  .  .
f   .  X  .  .  .  .  .  .  X
g   .  .  .  .  .  .  .  .  .
h   .  .  .  .  .  .  .  .  .
i   .  .  .  .  .  .  .  .  .
t.m = _mm_sub_epi64(left.m, pawns.m);
t.m = _mm_srli_epi64(_mm_and_si128(t.m, left.m), 8);
s.m = _mm_andnot_si128(left.m, _mm_sub_epi64(left.m, t.m));
このsがwhite側の答えとなる
	9  8  7  6  5  4  3  2  1 5筋に１が立っている、9段は除いている
a   .  .  .  .  X  .  .  .  .
b   .  .  .  .  X  .  .  .  .
c   .  .  .  .  X  .  .  .  .
d   .  .  .  .  X  .  .  .  .
e   .  .  .  .  X  .  .  .  .
f   .  .  .  .  X  .  .  .  .
g   .  .  .  .  X  .  .  .  .
h   .  .  .  .  X  .  .  .  .
i   .  .  .  .  .  .  .  .  .
*/
	bitboard rank = rank_mask[rank9];
	bitboard s,t;
	t.m = _mm_sub_epi64(rank.m, pawns.m);
	if (c == black) {
		t.m = _mm_srli_epi64(_mm_and_si128(t.m, rank.m), 7);
		s.m = _mm_xor_si128(rank.m, _mm_sub_epi64(rank.m, t.m));
		return s;
	}
	else {
		t.m = _mm_srli_epi64(_mm_and_si128(t.m, rank.m), 8);
		s.m = _mm_andnot_si128(rank.m, _mm_sub_epi64(rank.m, t.m));
		return s;
	}
}

//駒打ちの指し手生成,渡されるtargetには空き座標の位置bitboardが渡されている
int* generate_drop_moves(usi_handler_t* hd, int* ml, bitboard target) {
	board_t* bd = hd->bd;
	int us = bd->turn;
	int them = opposite_color(us);
	int ksq = bd->king_square[them];
	int mv;
	bitboard target2;
	//駒台に駒がなければそのまま帰る
	if (_mm_testz_si128(bd->hb->h[us], all_one_mask.m)) {
		return ml;
	}
	//pawnを打つ手
		//２歩を避けて歩が打てる座標をtarget2に設定する
	if (bd->hb->h[us].m128i_i8[pawn]>0) {
		bitboard pawns;
		pawns.m = _mm_and_si128(bd->bytype_bb[pawn].m, bd->bycolor_bb[us].m);
		target2.m = _mm_and_si128(target.m,pawn_drop_mask(us,pawns).m);
	}
		//打歩詰めの回避,peにはpawnで王手が可能な位置bitboardが入る。打歩詰めならtarget2からその座標は除去する(TODO ただしこのままだと王頭に歩を打っただけで打ち歩詰めと判定してしまう、改良が必要)
	bitboard pe = pawn_attack_mask[them][ksq];
	if (!_mm_testz_si128(_mm_and_si128(pe.m, target2.m), all_one_mask.m)) {
		int to = first_one_from_nodelete(pe);
		if (!legal_drop(to)) {
			target2.m = _mm_xor_si128(target2.m, pe.m);
		}
	}
	for (; !(_mm_testz_si128(target2.m, all_one_mask.m));) {
		int to = first_one_from(&target2);
		if (us == black) {
			mv = 1 << 15 | bpawn << 7 | to;
		}
		else {
			mv = 1 << 15 | wpawn << 7 | to;
		}
		arrput(ml, mv);
	}
	//pawn以外の打つ手
	int drop_piece[8];
	int r1, r2;
	int to;
	if (us == black) {
		r1 = rank1;
		r2 = rank2;
	}
	else {
		r1 = rank9;
		r2 = rank8;
	}
	for (int hp = lance; hp <= gold; hp++) {
		drop_piece[hp] = (1 << 15) | (us ? hp + 16 : hp) << 7;
	}
	if (us == black) {
		for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {
			to = first_one_from(&target);
			if ((bd->hb->h[us].m128i_i8[lance] > 0) && (set_rank(to) > r1)) {
				mv = drop_piece[lance] + to;
				arrput(ml, mv);
			}
			if ((bd->hb->h[us].m128i_i8[knight] > 0) && (set_rank(to) > r2)) {
				mv = drop_piece[knight] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[silver] > 0) {
				mv = drop_piece[silver] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[bishop] > 0) {
				mv = drop_piece[bishop] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[rook] > 0) {
				mv = drop_piece[rook] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[gold] > 0) {
				mv = drop_piece[gold] + to;
				arrput(ml, mv);
			}
		}
	}
	else {
		for (; !(_mm_testz_si128(target.m, all_one_mask.m));) {
			to = first_one_from(&target);
			if ((bd->hb->h[us].m128i_i8[lance] > 0) && (set_rank(to) < r1)) {
				mv = drop_piece[lance] + to;
				arrput(ml, mv);
			}
			if ((bd->hb->h[us].m128i_i8[knight] > 0) && (set_rank(to) < r2)) {
				mv = drop_piece[knight] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[silver] > 0) {
				mv = drop_piece[silver] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[bishop] > 0) {
				mv = drop_piece[bishop] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[rook] > 0) {
				mv = drop_piece[rook] + to;
				arrput(ml, mv);
			}
			if (bd->hb->h[us].m128i_i8[gold] > 0) {
				mv = drop_piece[gold] + to;
				arrput(ml, mv);
			}
		}
	}
	return ml;
}

//ダミー(TODO)
void gen_checks_moves(usi_handler_t* hd, int* ml) {
	return ml;
}


//手番側に王手がかかっているときに、王手を回避する手を生成する。生成できなければ詰みとなる。
void gen_evasion_moves(usi_handler_t* hd, move_list_t* pml) {
	/*
	occから自王の位置bitを消す理由
	ksqは自王の座標、sqが王手をかけている駒、ここではrookとする。|は盤の終わり

	sq      ksq　　　　|
	通常sqからksqに利きが利いて王手がかかっているというのは
	sq x x x ksq       |
	となる。ここでksqの右側に利きbitがないのでksqは右に回避すればよいと誤判定する
	そこでksqのbitを消してやるとsqからの利きbitは次のようになる
	sq x x x x x x x x |
	これでksqは右側に回避してはいけないことが判定できる
	*/
	board_t* bd = hd->bd;
	int us = hd->bd->turn;
	//王手をかけている駒の利きbitboardの初期化
	bitboard attacks_bb = all_zero_mask;
	//現局面で王手をかけている駒の位置bitboard
	bitboard checker_bb = hd->st->checkersBB;
	//王手をかけている駒の数を数える、カウンター
	int checkers_cnt = 0;
	//王手をかけられている王の座標
	int ksq = bd->king_square[us];
	//王手をかけられているkingを全駒位置bitboardから消す
	bitboard occ;
	occ.m = _mm_xor_si128(bd->bytype_bb[ALL_PIECE].m, sq_mask[ksq].m);
	//王手をかけている駒の座標
	int csq;
	int* ml = pml->mv;
	int mv;
	do {
		checkers_cnt++;
		csq = first_one_from(&checker_bb);
		int pc = bd->mb[csq];
		attacks_bb.m = _mm_or_si128(attacks_bb.m, attack_from(pc, csq, occ).m);

	} while (!(_mm_testz_si128(checker_bb.m, all_one_mask.m)));
	//王の移動により王手を回避する。ただし、王の移動先に王手をかけた駒以外の利きが存在する可能性があり、その場合自殺手となるが現状では抑制できていいない（完全ではない）
	bitboard bb1,bb2;
	bb1.m = _mm_or_si128(bd->bycolor_bb[us].m, attacks_bb.m);
	bb2.m = _mm_andnot_si128(bb1.m,king_attack_mask[ksq].m);
	for (; !(_mm_testz_si128(bb2.m, all_one_mask.m));) {
		int to = first_one_from(&bb2);
		mv = bd->mb[to] << 24 | bd->mb[ksq] << 16 | ksq << 7 | to;
		arrput(ml, mv);
	}
	//checkers_cnt（王手をかけている駒の数）が２なら回避する方法は王の移動だけとなるのでこれ以降の回避手の生成はなし
	if (checkers_cnt <= 1) {
		//1)王手している駒を王以外がとる
		//2)王手している駒と王の間に駒を移動させる（移動合駒）
		//3)王手している駒と王の間に駒を打つ（合い駒打ち）
		//target1: 王手している駒と王との間の座標   ksq x x x sq        3)に適用
		//target2: 王手している駒と王との間の座標 + 王手している駒の座標  1)+2)に適用
		//                                        ksq       sq
		//                                            x x x x
		//between_mask[sq1][sq2]はsq1,sq2のbitは入らない
		bitboard target1, target2;
		target1 = between_mask[csq][ksq];
		target2.m = _mm_or_si128(target1.m, sq_mask[csq].m);
		ml = generate_pawn_moves(hd, ml, target2);
		ml = generate_lns_moves(hd, ml, lance, target2);
		ml = generate_lns_moves(hd, ml, knight, target2);
		ml = generate_lns_moves(hd, ml, silver, target2);
		ml = generate_br_moves(hd, ml, target2);
		ml = generate_ghd_moves(hd, ml, target2);
		ml = generate_drop_moves(hd, ml, target1);
	}
	pml->mv = ml;
	return;
}

//駒がない座標を1にして返す
bitboard empties(usi_handler_t* hd) {
	bitboard bb;
	bb.m = _mm_xor_si128(hd->bd->bytype_bb[ALL_PIECE].m, all_one_mask.m);
	return bb;
}

//自駒でない座標（空いている座標＋敵駒のいる座標)
bitboard all_possible(usi_handler_t* hd,int c) {
	bitboard bb;
	bb = hd->bd->bycolor_bb[c];
	bb.m = _mm_andnot_si128(bb.m, all_one_mask.m);
	return bb;
}

//成駒になる可能性のある着手ならtrue
_Bool can_promote(int c, int sq) {
	int r = set_rank(sq);
	return 0x1c00007u & (1u << ((c << 4) + r));
}

