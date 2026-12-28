#include <stdio.h>
#include <windows.h>

#include "unity.h"
#include "../shogi/bitboard.h"
#include "../shogi/position.h"
#include "../shogi/usi.h"
#include "test_bitboard.h"
#include "test_position.h"

void setUp(void) {}
void tearDown(void) {}


void test_thinking() {
	printf("-----------test_thinking----------------------------------\n");
	test_all_possible();
	test_empties();
	test_generate_pawn_moves();
	test_generate_lns_moves();
	test_generate_br_moves();
	test_generate_ghdk_moves();
	test_pawn_drop_mask();
	test_generate_drop_moves();
	test_gen_general();
	test_gen_evasion_moves();
	test_attacks_from();
	test_canmove_without_promotion();
	test_can_promote();
	test_possible_moves();
	test_is_double_pawn();
	test_do_thinking();
}

void test_stb_ds() {
	printf("-----------test_stb_ds------------------------------------\n");
	test_stb_array();
}

void test_engine() {
	printf("-----------test_engine------------------------------------\n");
	test_handbitboard();
	test_move_chop();
	test_strip_pmoto();
	test_initial_to_piecetype();
	test_usi_to_move();
	test_move_to_usi();
	test_piece_color();
	//test_go();	2026/12/16 test範囲が大きすぎるので中止
}
void test_usi() {
	printf("-----------test_usi---------------------------------------\n");
	test_shorten_space();
	test_command_queue();
	test_handle();
	test_handle_position();
}

void test_position() {
	printf("-----------test_position----------------------------------\n");
	init_tables();
	test_set_file();
	test_set_rank();
	TEST_ASSERT_TRUE(test_set_square());
	test_usisq_to_movesq();
	test_movesq_to_usisq();
	test_new_square_relation_direct();
	test_square_relation();
	test_opposite_color();
	test_inverse();
	test_piece_to_piecetype();
	test_piece_to_color();
	test_piecetype_to_piece();
	test_is_jump();
	test_rank_usi_string();
	test_file_usi_string();
	test_square_inverse();
	test_file_inverse();
	test_rank_inverse();
	test_can_promote_area();
	test_set_board();
	test_attacks_to();
	test_checker();
	test_is_check();
	test_set_check_info();
	test_do_move();
	test_undo_move();
	test_print_board();
}

void test_bitboard() {
	printf("-----------test_bitboard----------------------------------\n");
	init_tables();
	test_new_sq_mask();
	test_new_file_mask();
	test_new_rank_mask();
	test_new_all_one_mask();
	test_new_all_zero_mask();
	test_new_in_front_mask();
	test_new_enemy_mask();
	test_set_biton();
	test_set_bitboard();
	test_first_one_from();
	test_lance_block_mask();
	test_index_to_occupied();
	test_lance_attack_calc();
	test_new_lance_attack_mask();
	test_byte_reverse();
	test_unpack();
	test_decrement();
	test_new_rook_attack_rank_to_mask();
	test_rook_attack_rank();
	test_rook_attack_file();
	test_new_bishop_attack_to_mask();
	test_unpack256();
	test_decrement256();
	test_byte_reverse256();
	test_merge256();
	test_new_king_attack_mask();
	test_new_gold_attack_mask();
	test_new_silver_attack_mask();
	test_first_one_from_nodelete();
	test_star_mask();
	test_new_knight_attacks();
	test_new_pawn_attack_mask();
	test_new_between_mask();
	test_new_attack_to_edge();
	test_new_gold_check_table();
	test_new_silver_check_table();
	test_new_knight_check_table();
	test_new_lance_check_table();
	test_new_pawn_check_table();
	test_new_bishop_check_table();
	test_new_horse_check_table();
	test_new_neighbor_5x5_mask();
	test_lance_attack();
	test_bishop_attack();
	test_rook_attack();
	test_horse_attack();
	test_dragon_attack();
	test_attack_from();
}

int main() {
	UNITY_BEGIN();
	//テスト用関数にtest_とつけるのは慣用でありルールではない。テスト関数には引数なし、返り値なしで記述する
	RUN_TEST(test_bitboard);
	RUN_TEST(test_position);
	RUN_TEST(test_usi);
	RUN_TEST(test_engine);
	RUN_TEST(test_stb_ds);
	RUN_TEST(test_thinking);
	return UNITY_END();;
}

