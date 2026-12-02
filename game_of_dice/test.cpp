#include<iostream>
#include<array>
#include"scoring.h"
#include<vector>
#include "game_state.h"

/*
int main(){
	//score selection testing
    {
        //1,1,1 should be 1000 points
        std::array<int, 7> thrown = { 0,3,0,0,0,0,0 };
        std::array<int, 7> selected = { 0,3,0,0,0,0,0 };
        std::cout << "1,1,1 " << score_selection(selected, thrown) << "\n";
    }

    {
        //5 should be 50 points
        std::array<int, 7> thrown = { 0,0,0,0,0,1,0 };
        std::array<int, 7> selected = { 0,0,0,0,0,1,0 };
        std::cout << "5 "<<score_selection(selected, thrown) << "\n";
    }

    {
        //2,2,3 should be 0
        std::array<int, 7> thrown = { 0,0,2,1,0,0,0 };
        std::array<int, 7> selected = { 0,0,2,1,0,0,0 };
        std::cout <<"2,2,3 "<< score_selection(selected, thrown) << "\n";
    }

    {
        ///small straight should be 500 points
        std::array<int, 7>thrown = { 0, 1, 1, 1, 1, 1, 0 };
        std::array<int, 7>selected = { 0, 1, 1, 1, 1, 1, 0 };
        std::cout << "Small stright "<<score_selection(selected, thrown) << "\n";
    }

    {
        //big straight should be 750 points
        std::array<int, 7>thrown = { 0, 0, 1, 1, 1, 1, 1 };
        std::array<int, 7>selected = { 0, 0, 1, 1, 1, 1, 1 };
        std::cout << "Big stright "<<score_selection(selected, thrown) << "\n";
    }

    {
        //full straight should be 1500 ponts
        std::array<int, 7>thrown = { 0, 1, 1, 1, 1, 1, 1 };
        std::array<int, 7>selected = { 0, 1, 1, 1, 1, 1, 1 };
        std::cout << "Full stright "<<score_selection(selected, thrown) << "\n";
    }

    {
        //4,4,4,4 should be 800 points
        std::array<int, 7>thrown = { 0, 0, 0, 0, 4, 0, 0 };
        std::array<int, 7>selected = { 0, 0, 0, 0, 4, 0, 0 };
        std::cout << "4,4,4,4 "<< score_selection(selected, thrown) << "\n";
    }

    {
        //more marked than rolled. Invalid
        std::array<int, 7>thrown = { 0, 0, 0, 2, 0, 0, 0 };
        std::array<int, 7>selected = { 0, 0, 0, 3, 0, 0, 0 };
        std::cout <<"More marked than rolled "<< score_selection(selected, thrown) << "\n";
    }

    {
        //Nothing marked. Invalid
        std::array<int, 7>thrown = { 0, 1, 0, 0, 0, 0, 0 };
        std::array<int, 7>selected = { 0, 0, 0, 0, 0, 0, 0 };
        std::cout << "Nothing marked "<<score_selection(selected, thrown) << "\n";
    }

    {
        //1,1 thrown, only 1 marked. Should be 100 points.
        std::array<int, 7>thrown = { 0, 2, 0, 0, 0, 0, 0 };
        std::array<int, 7>selected = { 0, 1, 0, 0, 0, 0, 0 };
        std::cout << "1,1 thrown; 1 marked "<< score_selection(selected, thrown) << "\n";
    }

    {
        //small stright,5 should be 550 points
        std::array<int, 7>thrown = { 0, 1, 1, 1, 1, 2, 0 };
        std::array<int, 7>selected = { 0, 1, 1, 1, 1, 2, 0 };
        std::cout << "Small stright, 5 "<<score_selection(selected, thrown) << "\n";
    }

    //game state testing
    {
        GameState st = new_game(10000);
        std::cout << "new_game: user_score=" << st.user_score
            << ", dice_remaining=" << st.dice_remaining << "\n";
    }
    {
        GameState st = new_game(10000);
        st.turn_points = 350;
        new_turn(st);
        std::cout << "new_turn: turn_points=" << st.turn_points
            << ", dice_remaining=" << st.dice_remaining << "\n";
    }
    {
        GameState st = new_game(10000);
        st.user_score = 10500;
        std::cout << "winner_is (PLAYER_1, score 10500): "
            << winner_is(st, Player::PLAYER_1) << "\n";
    }

    //test generate_scoring_options
    {
        std::array<int, 7>available = { 0,2,0,0,0,1,0 };
        std::vector<ScoringOption> options = generate_scoring_options(available);
        std::cout << "Number of scoring options for 1,1,5: " << options.size() << "\n";
        for (const ScoringOption& option : options) {
            std::cout << "Option worth: " << option.points << " points\n";
        }
    }
return 0;
}
*/