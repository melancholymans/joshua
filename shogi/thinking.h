#pragma once

enum {
	quiets = 0,
	captures = 1,
	captures_pro_plus = 4,
	quiets_pro_minus = 5,
	evasions = 8,
	non_evasions = 10,
	legal = 12,
	checks = 14,
	recaptures = 18
};

typedef struct {
	int* mv;
}move_list_t;

int do_thinking(usi_handler_t* hd);
void generate(usi_handler_t* hd, move_list_t* pml, int gen_type);
void gen_general(usi_handler_t* hd, move_list_t* pml, int gen_type);
int* generate_pawn_moves(usi_handler_t* hd, int gen_type, int* ml, int pt, bitboard target);
void gen_checks_moves(usi_handler_t* hd, int* ml);
void gen_evasion_moves(usi_handler_t* hd, int* ml);
int* generate_piece_moves(usi_handler_t* hd, int gentype, int* ml, int pt, bitboard target);
int* generate_drop_moves(usi_handler_t* hd, int* ml, bitboard target);
bitboard empties(usi_handler_t* hd);
bitboard all_possible(usi_handler_t* hd, int c);
bitboard pieces(int c);
int* possible_moves(usi_handler_t* hd);
_Bool is_double_pawn(usi_handler_t* hd, int sq, int pc);
_Bool canmove_without_promotion(int to, int pt, int c);
//_Bool can_promote(int sq, int pt);
_Bool can_promote(int c, int sq);
int* attacks_from(usi_handler_t* hd, int pc, int sq, int turn);
int* attacks_bsilver(int sq);
int* attacks_bbishop(usi_handler_t* hd, int sq);
int* attacks_brook(usi_handler_t* hd, int sq);
int* attacks_bgold(int sq);
int* attaks_bking(int sq);
int* attacks_bhorse(usi_handler_t* hd, int sq);
int* attacks_bdragon(usi_handler_t* hd, int sq);
int* attacks_wsilver(int sq);
int* attacks_wgold(int sq);
