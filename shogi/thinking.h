#pragma once

enum gen_type{
	general = 1,
	evasions = 2,
	checks = 3,
};

enum target_type {
	all_target = 0,
	quiets = 1,
	captures = 2,
	captures_pro_plus = 3,
	quiets_pro_minus = 4,
	non_evasions = 5,
	legal = 6,
	recaptures = 7
};

typedef struct {
	int* mv;
}move_list_t;

move_list_t* new_move_list();
int do_thinking(usi_handler_t* hd);
void move_picker(usi_handler_t* hd, move_list_t* pml, int gen_type);
void gen_general(usi_handler_t* hd, move_list_t* pml);
int* generate_pawn_moves(usi_handler_t* hd, int* ml, bitboard target);
int* make_move_target(usi_handler_t* hd, int from, int pt, bitboard target, int* ml);
int* generate_lns_moves(usi_handler_t* hd, int* ml, int pt, bitboard target);
int* generate_br_moves(usi_handler_t* hd, int* ml, bitboard target);
int* generate_ghdk_moves(usi_handler_t* hd, int* ml, bitboard target);
bitboard pawn_drop_mask(int c, bitboard pawns);
void gen_checks_moves(usi_handler_t* hd, int* ml);
void gen_evasion_moves(usi_handler_t* hd, move_list_t* pml);
int* generate_drop_moves(usi_handler_t* hd, int* ml, bitboard target);
bitboard empties(usi_handler_t* hd);
bitboard all_possible(usi_handler_t* hd, int c);
_Bool can_promote(int c, int sq);
