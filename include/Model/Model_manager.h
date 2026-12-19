#ifndef _MODEL_MANAGER_H_
#define _MODEL_MANAGER_H_

#include "Model\Model.h"
#include "Scene\Scene.h"

enum class Model_type
{
    numbers_s,
    numbers_b,
    numbers_b_thin,
    letters,
    icons,
    others,
    interpunctions
};

class Model_manager
{
  public:
    Model_manager()
    {
        int id;
        // numbers
        {
            // 0
            {
                id = 0;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {1, 0, 0, 1});
                numbers_b[id].set(2, {1, 0, 0, 1});
                numbers_b[id].set(3, {1, 0, 0, 1});
                numbers_b[id].set(4, {1, 0, 0, 1});
                numbers_b[id].set(5, {1, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {1, 0, 1});
                numbers_s[id].set(2, {1, 0, 1});
                numbers_s[id].set(3, {1, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
                numbers_b_thin[id].init(3, 7);
                numbers_b_thin[id].set(0, {1, 1, 1});
                numbers_b_thin[id].set(1, {1, 0, 1});
                numbers_b_thin[id].set(2, {1, 0, 1});
                numbers_b_thin[id].set(3, {1, 0, 1});
                numbers_b_thin[id].set(4, {1, 0, 1});
                numbers_b_thin[id].set(5, {1, 0, 1});
                numbers_b_thin[id].set(6, {1, 1, 1});
            }
            // 1
            {
                id = 1;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {0, 0, 1, 0});
                numbers_b[id].set(1, {0, 1, 1, 0});
                numbers_b[id].set(2, {0, 0, 1, 0});
                numbers_b[id].set(3, {0, 0, 1, 0});
                numbers_b[id].set(4, {0, 0, 1, 0});
                numbers_b[id].set(5, {0, 0, 1, 0});
                numbers_b[id].set(6, {0, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {0, 0, 1});
                numbers_s[id].set(1, {0, 0, 1});
                numbers_s[id].set(2, {0, 0, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {0, 0, 1});
                numbers_b_thin[id].init(3, 7);
                numbers_b_thin[id].set(0, {0, 1, 0});
                numbers_b_thin[id].set(1, {1, 1, 0});
                numbers_b_thin[id].set(2, {0, 1, 0});
                numbers_b_thin[id].set(3, {0, 1, 0});
                numbers_b_thin[id].set(4, {0, 1, 0});
                numbers_b_thin[id].set(5, {0, 1, 0});
                numbers_b_thin[id].set(6, {1, 1, 1});
            }
            // 2
            {
                id = 2;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {0, 0, 0, 1});
                numbers_b[id].set(2, {0, 0, 0, 1});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {1, 0, 0, 0});
                numbers_b[id].set(5, {1, 0, 0, 0});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {0, 0, 1});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {1, 0, 0});
                numbers_s[id].set(4, {1, 1, 1});
                numbers_b_thin[id].init(3, 7);
                numbers_b_thin[id].set(0, {1, 1, 1});
                numbers_b_thin[id].set(1, {0, 0, 1});
                numbers_b_thin[id].set(2, {0, 0, 1});
                numbers_b_thin[id].set(3, {1, 1, 1});
                numbers_b_thin[id].set(4, {1, 0, 0});
                numbers_b_thin[id].set(5, {1, 0, 0});
                numbers_b_thin[id].set(6, {1, 1, 1});
            }
            // 3
            {
                id = 3;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {0, 0, 0, 1});
                numbers_b[id].set(2, {0, 0, 0, 1});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {0, 0, 0, 1});
                numbers_b[id].set(5, {0, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {0, 0, 1});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
                numbers_b_thin[id].init(3, 7);
                numbers_b_thin[id].set(0, {1, 1, 1});
                numbers_b_thin[id].set(1, {0, 0, 1});
                numbers_b_thin[id].set(2, {0, 0, 1});
                numbers_b_thin[id].set(3, {1, 1, 1});
                numbers_b_thin[id].set(4, {0, 0, 1});
                numbers_b_thin[id].set(5, {0, 0, 1});
                numbers_b_thin[id].set(6, {1, 1, 1});
            }
            // 4
            {
                id = 4;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 0, 0, 1});
                numbers_b[id].set(1, {1, 0, 0, 1});
                numbers_b[id].set(2, {1, 0, 0, 1});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {0, 0, 0, 1});
                numbers_b[id].set(5, {0, 0, 0, 1});
                numbers_b[id].set(6, {0, 0, 0, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 0, 1});
                numbers_s[id].set(1, {1, 0, 1});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {0, 0, 1});
                numbers_b_thin[id].init(3, 7);
                numbers_b_thin[id].set(0, {1, 0, 1});
                numbers_b_thin[id].set(1, {1, 0, 1});
                numbers_b_thin[id].set(2, {1, 0, 1});
                numbers_b_thin[id].set(3, {1, 1, 1});
                numbers_b_thin[id].set(4, {0, 0, 1});
                numbers_b_thin[id].set(5, {0, 0, 1});
                numbers_b_thin[id].set(6, {0, 0, 1});
            }
            // 5
            {
                id = 5;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {1, 0, 0, 0});
                numbers_b[id].set(2, {1, 0, 0, 0});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {0, 0, 0, 1});
                numbers_b[id].set(5, {0, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {1, 0, 0});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
            }
            // 6
            {
                id = 6;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {1, 0, 0, 0});
                numbers_b[id].set(2, {1, 0, 0, 0});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {1, 0, 0, 1});
                numbers_b[id].set(5, {1, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {1, 0, 0});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {1, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
            }
            // 7
            {
                id = 7;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {0, 0, 0, 1});
                numbers_b[id].set(2, {0, 0, 0, 1});
                numbers_b[id].set(3, {0, 0, 0, 1});
                numbers_b[id].set(4, {0, 0, 0, 1});
                numbers_b[id].set(5, {0, 0, 0, 1});
                numbers_b[id].set(6, {0, 0, 0, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {0, 0, 1});
                numbers_s[id].set(2, {0, 0, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {0, 0, 1});
            }
            // 8
            {
                id = 8;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {1, 0, 0, 1});
                numbers_b[id].set(2, {1, 0, 0, 1});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {1, 0, 0, 1});
                numbers_b[id].set(5, {1, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {1, 0, 1});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {1, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
            }
            // 9
            {
                id = 9;
                numbers_b[id].init(4, 7);
                numbers_b[id].set(0, {1, 1, 1, 1});
                numbers_b[id].set(1, {1, 0, 0, 1});
                numbers_b[id].set(2, {1, 0, 0, 1});
                numbers_b[id].set(3, {1, 1, 1, 1});
                numbers_b[id].set(4, {0, 0, 0, 1});
                numbers_b[id].set(5, {0, 0, 0, 1});
                numbers_b[id].set(6, {1, 1, 1, 1});
                numbers_s[id].init(3, 5);
                numbers_s[id].set(0, {1, 1, 1});
                numbers_s[id].set(1, {1, 0, 1});
                numbers_s[id].set(2, {1, 1, 1});
                numbers_s[id].set(3, {0, 0, 1});
                numbers_s[id].set(4, {1, 1, 1});
            }
        }
        // letters
        {
            // A
            {
                id = 0;
                letters[id].init(5, 7);
                letters[id].set(0, {0, 0, 1, 0, 0});
                letters[id].set(1, {0, 1, 0, 1, 0});
                letters[id].set(2, {0, 1, 0, 1, 0});
                letters[id].set(3, {1, 1, 1, 1, 1});
                letters[id].set(4, {1, 0, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 0, 1});
                letters[id].set(6, {1, 0, 0, 0, 1});
            }
            // B
            {
                id = 1;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 1, 1, 0});
                letters[id].set(4, {1, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {1, 1, 1, 0});
            }
            // C
            {
                id = 2;
                letters[id].init(4, 7);
                letters[id].set(0, {0, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {1, 0, 0, 0});
                letters[id].set(4, {1, 0, 0, 0});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {0, 1, 1, 0});
            }
            // D
            {
                id = 3;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 0, 0});
                letters[id].set(1, {1, 0, 1, 0});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 0, 0, 1});
                letters[id].set(4, {1, 0, 0, 1});
                letters[id].set(5, {1, 0, 1, 0});
                letters[id].set(6, {1, 1, 0, 0});
            }
            // E
            {
                id = 4;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 1});
                letters[id].set(1, {1, 0, 0, 0});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {1, 1, 1, 1});
                letters[id].set(4, {1, 0, 0, 0});
                letters[id].set(5, {1, 0, 0, 0});
                letters[id].set(6, {1, 1, 1, 1});
            }
            // F
            {
                id = 5;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 1});
                letters[id].set(1, {1, 0, 0, 0});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {1, 1, 1, 1});
                letters[id].set(4, {1, 0, 0, 0});
                letters[id].set(5, {1, 0, 0, 0});
                letters[id].set(6, {1, 0, 0, 0});
            }
            // G
            {
                id = 6;
                letters[id].init(4, 7);
                letters[id].set(0, {0, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {1, 0, 1, 1});
                letters[id].set(4, {1, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {0, 1, 1, 1});
            }
            // H
            {
                id = 7;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 1, 1, 1});
                letters[id].set(4, {1, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {1, 0, 0, 1});
            }
            // I
            {
                id = 8;
                letters[id].init(3, 7);
                letters[id].set(0, {1, 1, 1});
                letters[id].set(1, {0, 1, 0});
                letters[id].set(2, {0, 1, 0});
                letters[id].set(3, {0, 1, 0});
                letters[id].set(4, {0, 1, 0});
                letters[id].set(5, {0, 1, 0});
                letters[id].set(6, {1, 1, 1});
            }
            // J
            {
                id = 9;
                letters[id].init(4, 7);
                letters[id].set(0, {0, 1, 1, 1});
                letters[id].set(1, {0, 0, 1, 0});
                letters[id].set(2, {0, 0, 1, 0});
                letters[id].set(3, {0, 0, 1, 0});
                letters[id].set(4, {0, 0, 1, 0});
                letters[id].set(5, {1, 0, 1, 0});
                letters[id].set(6, {0, 1, 0, 0});
            }
            // K
            {
                id = 10;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 1, 0});
                letters[id].set(3, {1, 1, 0, 0});
                letters[id].set(4, {1, 0, 1, 0});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {1, 0, 0, 1});
            }
            // L
            {
                id = 11;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 0, 0, 0});
                letters[id].set(1, {1, 0, 0, 0});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {1, 0, 0, 0});
                letters[id].set(4, {1, 0, 0, 0});
                letters[id].set(5, {1, 0, 0, 0});
                letters[id].set(6, {1, 1, 1, 1});
            }
            // M
            {
                id = 12;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 0, 0, 0, 1});
                letters[id].set(1, {1, 1, 0, 1, 1});
                letters[id].set(2, {1, 1, 0, 1, 1});
                letters[id].set(3, {1, 0, 1, 0, 1});
                letters[id].set(4, {1, 0, 1, 0, 1});
                letters[id].set(5, {1, 0, 1, 0, 1});
                letters[id].set(6, {1, 0, 1, 0, 1});
            }
            // N
            {
                id = 13;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 1, 0, 0, 1});
                letters[id].set(1, {1, 1, 0, 0, 1});
                letters[id].set(2, {1, 0, 1, 0, 1});
                letters[id].set(3, {1, 0, 1, 0, 1});
                letters[id].set(4, {1, 0, 1, 0, 1});
                letters[id].set(5, {1, 0, 0, 1, 1});
                letters[id].set(6, {1, 0, 0, 1, 1});
            }
            // O
            {
                id = 14;
                letters[id].init(5, 7);
                letters[id].set(0, {0, 1, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0, 1});
                letters[id].set(3, {1, 0, 0, 0, 1});
                letters[id].set(4, {1, 0, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 0, 1});
                letters[id].set(6, {0, 1, 1, 1, 0});
            }
            // P
            {
                id = 15;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 1, 1, 0});
                letters[id].set(4, {1, 0, 0, 0});
                letters[id].set(5, {1, 0, 0, 0});
                letters[id].set(6, {1, 0, 0, 0});
            }
            // Q
            {
                id = 16;
                letters[id].init(5, 7);
                letters[id].set(0, {0, 1, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0, 1});
                letters[id].set(3, {1, 0, 0, 0, 1});
                letters[id].set(4, {1, 0, 1, 0, 1});
                letters[id].set(5, {1, 0, 0, 1, 1});
                letters[id].set(6, {0, 1, 1, 1, 1});
            }
            // R
            {
                id = 17;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 1, 1, 0});
                letters[id].set(4, {1, 0, 1, 0});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {1, 0, 0, 1});
            }
            // S
            {
                id = 18;
                letters[id].init(4, 7);
                letters[id].set(0, {0, 1, 1, 0});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0});
                letters[id].set(3, {0, 1, 1, 0});
                letters[id].set(4, {0, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {0, 1, 1, 0});
            }
            // T
            {
                id = 19;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 1, 1, 1, 1});
                letters[id].set(1, {0, 0, 1, 0, 0});
                letters[id].set(2, {0, 0, 1, 0, 0});
                letters[id].set(3, {0, 0, 1, 0, 0});
                letters[id].set(4, {0, 0, 1, 0, 0});
                letters[id].set(5, {0, 0, 1, 0, 0});
                letters[id].set(6, {0, 0, 1, 0, 0});
            }
            // U
            {
                id = 20;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 1});
                letters[id].set(3, {1, 0, 0, 1});
                letters[id].set(4, {1, 0, 0, 1});
                letters[id].set(5, {1, 0, 0, 1});
                letters[id].set(6, {0, 1, 1, 0});
            }
            // V
            {
                id = 21;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 0, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 0, 1});
                letters[id].set(2, {1, 0, 0, 0, 1});
                letters[id].set(3, {0, 1, 0, 1, 0});
                letters[id].set(4, {0, 1, 0, 1, 0});
                letters[id].set(5, {0, 0, 1, 0, 0});
                letters[id].set(6, {0, 0, 1, 0, 0});
            }
            // W
            {
                id = 22;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 0, 1, 0, 1});
                letters[id].set(1, {1, 0, 1, 0, 1});
                letters[id].set(2, {1, 0, 1, 0, 1});
                letters[id].set(3, {1, 0, 1, 0, 1});
                letters[id].set(4, {1, 0, 1, 0, 1});
                letters[id].set(5, {0, 1, 0, 1, 0});
                letters[id].set(6, {0, 1, 0, 1, 0});
            }
            // X
            {
                id = 23;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 0, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 0, 1});
                letters[id].set(2, {0, 1, 0, 1, 0});
                letters[id].set(3, {0, 0, 1, 0, 0});
                letters[id].set(4, {0, 1, 0, 1, 0});
                letters[id].set(5, {1, 0, 0, 0, 1});
                letters[id].set(6, {1, 0, 0, 0, 1});
            }
            // Y
            {
                id = 24;
                letters[id].init(5, 7);
                letters[id].set(0, {1, 0, 0, 0, 1});
                letters[id].set(1, {1, 0, 0, 0, 1});
                letters[id].set(2, {0, 1, 0, 1, 0});
                letters[id].set(3, {0, 0, 1, 0, 0});
                letters[id].set(4, {0, 0, 1, 0, 0});
                letters[id].set(5, {0, 0, 1, 0, 0});
                letters[id].set(6, {0, 0, 1, 0, 0});
            }
            // Z
            {
                id = 25;
                letters[id].init(4, 7);
                letters[id].set(0, {1, 1, 1, 1});
                letters[id].set(1, {0, 0, 0, 1});
                letters[id].set(2, {0, 0, 1, 0});
                letters[id].set(3, {0, 1, 0, 0});
                letters[id].set(4, {0, 1, 0, 0});
                letters[id].set(5, {1, 0, 0, 0});
                letters[id].set(6, {1, 1, 1, 1});
            }
        }
        // icons
        {
            // clock
            {
                id = 0;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 0, 1, 1, 1, 0, 0});
                icons[id].set(1, {0, 1, 0, 1, 0, 1, 0});
                icons[id].set(2, {1, 0, 0, 1, 0, 0, 1});
                icons[id].set(3, {1, 0, 0, 1, 1, 0, 1});
                icons[id].set(4, {1, 0, 0, 0, 0, 0, 1});
                icons[id].set(5, {0, 1, 0, 0, 0, 1, 0});
                icons[id].set(6, {0, 0, 1, 1, 1, 0, 0});
            }
            // calendar
            {
                id = 1;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 1, 0, 1, 0, 1, 0});
                icons[id].set(1, {1, 1, 1, 1, 1, 1, 1});
                icons[id].set(2, {1, 0, 0, 0, 0, 0, 1});
                icons[id].set(3, {1, 0, 1, 0, 1, 0, 1});
                icons[id].set(4, {1, 0, 0, 0, 0, 0, 1});
                icons[id].set(5, {1, 0, 1, 0, 1, 0, 1});
                icons[id].set(6, {1, 1, 1, 1, 1, 1, 1});
            }
            // count down
            {
                id = 2;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 1, 1, 1, 1, 1, 0});
                icons[id].set(1, {0, 1, 0, 0, 0, 1, 0});
                icons[id].set(2, {0, 0, 1, 1, 1, 0, 0});
                icons[id].set(3, {0, 0, 0, 1, 0, 0, 0});
                icons[id].set(4, {0, 0, 1, 0, 1, 0, 0});
                icons[id].set(5, {0, 1, 0, 0, 0, 1, 0});
                icons[id].set(6, {0, 1, 1, 1, 1, 1, 0});
            }
            // timer
            {
                id = 3;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 0, 1, 1, 1, 0, 0});
                icons[id].set(1, {0, 0, 0, 1, 0, 0, 1});
                icons[id].set(2, {0, 1, 1, 1, 1, 1, 0});
                icons[id].set(3, {1, 0, 0, 1, 0, 0, 1});
                icons[id].set(4, {1, 0, 0, 1, 1, 0, 1});
                icons[id].set(5, {1, 0, 0, 0, 0, 0, 1});
                icons[id].set(6, {0, 1, 1, 1, 1, 1, 0});
            }
            // weather
            {
                id = 4;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 0, 0, 0, 1, 1, 0});
                icons[id].set(1, {0, 0, 0, 1, 0, 0, 1});
                icons[id].set(2, {0, 0, 1, 1, 1, 0, 1});
                icons[id].set(3, {0, 1, 0, 0, 0, 1, 0});
                icons[id].set(4, {1, 0, 0, 0, 0, 0, 1});
                icons[id].set(5, {1, 1, 1, 1, 1, 1, 1});
                icons[id].set(6, {0, 0, 0, 0, 0, 0, 0});
            }
            // game
            {
                id = 5;
                icons[id].init(7, 7);
                icons[id].set(0, {1, 1, 1, 1, 0, 0, 0});
                icons[id].set(1, {1, 0, 0, 1, 0, 0, 1});
                icons[id].set(2, {1, 0, 0, 1, 0, 0, 0});
                icons[id].set(3, {1, 0, 0, 1, 0, 0, 0});
                icons[id].set(4, {1, 0, 0, 1, 0, 0, 1});
                icons[id].set(5, {1, 0, 0, 1, 1, 1, 1});
                icons[id].set(6, {1, 0, 0, 0, 0, 0, 0});
            }
            // setting
            {
                id = 6;
                icons[id].init(7, 7);
                icons[id].set(0, {0, 0, 0, 0, 0, 0, 0});
                icons[id].set(1, {0, 0, 1, 0, 0, 0, 0});
                icons[id].set(2, {1, 1, 1, 1, 1, 1, 1});
                icons[id].set(3, {0, 0, 1, 0, 0, 0, 0});
                icons[id].set(4, {0, 0, 0, 0, 1, 0, 0});
                icons[id].set(5, {1, 1, 1, 1, 1, 1, 1});
                icons[id].set(6, {0, 0, 0, 0, 1, 0, 0});
            }
            // debug
            {
                id = 7;
                icons[id].init(7, 7);
                icons[id].set(0, {1, 1, 0, 0, 0, 0, 0});
                icons[id].set(1, {1, 0, 1, 0, 0, 0, 0});
                icons[id].set(2, {1, 0, 1, 0, 1, 1, 1});
                icons[id].set(3, {1, 0, 1, 0, 1, 0, 1});
                icons[id].set(4, {1, 0, 1, 0, 1, 1, 1});
                icons[id].set(5, {1, 0, 1, 0, 1, 0, 0});
                icons[id].set(6, {1, 1, 0, 0, 1, 1, 1});
            }
        }
        // others
        {
            id = 0;
            others[id].init(32, 8);
            others[id].set(
                0, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0});
            others[id].set(
                1, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0});
            others[id].set(
                2, {1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0});
            others[id].set(
                3, {1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0});
            others[id].set(
                4, {1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0});
            others[id].set(
                5, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0});
            others[id].set(
                6, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0});
            others[id].set(
                7, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0});
        }
        // interpunctions
        {
            // ,
            {
                id = 0;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {0, 0});
                interpunctions[id].set(2, {0, 0});
                interpunctions[id].set(3, {0, 0});
                interpunctions[id].set(4, {0, 0});
                interpunctions[id].set(5, {0, 1});
                interpunctions[id].set(6, {1, 0});
            }
            // .
            {
                id = 1;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {0, 0});
                interpunctions[id].set(2, {0, 0});
                interpunctions[id].set(3, {0, 0});
                interpunctions[id].set(4, {0, 0});
                interpunctions[id].set(5, {0, 1});
                interpunctions[id].set(6, {0, 1});
            }
            // ?
            {
                id = 2;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {1, 0});
                interpunctions[id].set(1, {0, 1});
                interpunctions[id].set(2, {0, 1});
                interpunctions[id].set(3, {1, 0});
                interpunctions[id].set(4, {1, 0});
                interpunctions[id].set(5, {0, 0});
                interpunctions[id].set(6, {1, 0});
            }
            // !
            {
                id = 3;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 1});
                interpunctions[id].set(1, {0, 1});
                interpunctions[id].set(2, {0, 1});
                interpunctions[id].set(3, {0, 1});
                interpunctions[id].set(4, {0, 1});
                interpunctions[id].set(5, {0, 0});
                interpunctions[id].set(6, {0, 1});
            }
            // _
            {
                id = 4;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {0, 0});
                interpunctions[id].set(2, {0, 0});
                interpunctions[id].set(3, {0, 0});
                interpunctions[id].set(4, {0, 0});
                interpunctions[id].set(5, {0, 0});
                interpunctions[id].set(6, {1, 1});
            }
            // (
            {
                id = 5;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {0, 1});
                interpunctions[id].set(2, {1, 0});
                interpunctions[id].set(3, {1, 0});
                interpunctions[id].set(4, {1, 0});
                interpunctions[id].set(5, {0, 1});
                interpunctions[id].set(6, {0, 0});
            }
            // )
            {
                id = 6;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {1, 0});
                interpunctions[id].set(2, {0, 1});
                interpunctions[id].set(3, {0, 1});
                interpunctions[id].set(4, {0, 1});
                interpunctions[id].set(5, {1, 0});
                interpunctions[id].set(6, {0, 0});
            }
            // [
            {
                id = 7;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {1, 1});
                interpunctions[id].set(2, {1, 0});
                interpunctions[id].set(3, {1, 0});
                interpunctions[id].set(4, {1, 0});
                interpunctions[id].set(5, {1, 1});
                interpunctions[id].set(6, {0, 0});
            }
            // ]
            {
                id = 8;
                interpunctions[id].init(2, 7);
                interpunctions[id].set(0, {0, 0});
                interpunctions[id].set(1, {1, 1});
                interpunctions[id].set(2, {0, 1});
                interpunctions[id].set(3, {0, 1});
                interpunctions[id].set(4, {0, 1});
                interpunctions[id].set(5, {1, 1});
                interpunctions[id].set(6, {0, 0});
            }
            // +
            {
                id = 9;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 0});
                interpunctions[id].set(1, {0, 0, 0});
                interpunctions[id].set(2, {0, 1, 0});
                interpunctions[id].set(3, {1, 1, 1});
                interpunctions[id].set(4, {0, 1, 0});
                interpunctions[id].set(5, {0, 0, 0});
                interpunctions[id].set(6, {0, 0, 0});
            }
            // -
            {
                id = 10;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 0});
                interpunctions[id].set(1, {0, 0, 0});
                interpunctions[id].set(2, {0, 0, 0});
                interpunctions[id].set(3, {1, 1, 1});
                interpunctions[id].set(4, {0, 0, 0});
                interpunctions[id].set(5, {0, 0, 0});
                interpunctions[id].set(6, {0, 0, 0});
            }
            // *
            {
                id = 11;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 0});
                interpunctions[id].set(1, {0, 0, 0});
                interpunctions[id].set(2, {1, 0, 1});
                interpunctions[id].set(3, {0, 1, 0});
                interpunctions[id].set(4, {1, 0, 1});
                interpunctions[id].set(5, {0, 0, 0});
                interpunctions[id].set(6, {0, 0, 0});
            }
            // /
            {
                id = 12;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 1});
                interpunctions[id].set(1, {0, 0, 1});
                interpunctions[id].set(2, {0, 1, 0});
                interpunctions[id].set(3, {0, 1, 0});
                interpunctions[id].set(4, {0, 1, 0});
                interpunctions[id].set(5, {1, 0, 0});
                interpunctions[id].set(6, {1, 0, 0});
            }
            // =
            {
                id = 13;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 0});
                interpunctions[id].set(1, {0, 0, 0});
                interpunctions[id].set(2, {1, 1, 1});
                interpunctions[id].set(3, {0, 0, 0});
                interpunctions[id].set(4, {1, 1, 1});
                interpunctions[id].set(5, {0, 0, 0});
                interpunctions[id].set(6, {0, 0, 0});
            }
            //  
            {
                id = 14;
                interpunctions[id].init(3, 7);
                interpunctions[id].set(0, {0, 0, 0});
                interpunctions[id].set(1, {0, 0, 0});
                interpunctions[id].set(2, {0, 0, 0});
                interpunctions[id].set(3, {0, 0, 0});
                interpunctions[id].set(4, {0, 0, 0});
                interpunctions[id].set(5, {0, 0, 0});
                interpunctions[id].set(6, {0, 0, 0});
            }
        }
    }
    Model *get_model(Model_type lx, int id)
    {
        switch (lx)
        {
        case Model_type::numbers_s:
            return &numbers_s[id];
            break;
        case Model_type::numbers_b:
            return &numbers_b[id];
            break;
        case Model_type::numbers_b_thin:
            return &numbers_b_thin[id];
            break;
        case Model_type::letters:
            return &letters[id];
            break;
        case Model_type::others:
            return &others[id];
            break;
        case Model_type::icons:
            return &icons[id];
            break;
        case Model_type::interpunctions:
            return &interpunctions[id];
            break;
        }
        return nullptr;
    }
    Model *get_model(Model_type lx, Scene_type id)
    {
        return get_model(lx, static_cast<int>(id));
    }
    Model *get_letter(char l)
    {
        int id = 24;
        if (l >= 'A' && l <= 'Z')
        {
            id = l - 'A';
        }
        if (l >= 'a' && l <= 'z')
        {
            id = l - 'a';
        }
        return get_model(Model_type::letters, id);
    }
    Model *get_number(int n, bool small = 1, bool thin = 0)
    {
        if (small)
        {
            return get_model(Model_type::numbers_s, n);
        }
        else
        {
            if ((!thin) || n >= 5)
            {
                return get_model(Model_type::numbers_b, n);
            }
            else
            {
                return get_model(Model_type::numbers_b_thin, n);
            }
        }
    }
    Model *get_interpunction(char c)
    {
        switch (c)
        {
        case ',':
            return get_model(Model_type::interpunctions, 0);
        case '.':
            return get_model(Model_type::interpunctions, 1);
        case '?':
            return get_model(Model_type::interpunctions, 2);
        case '!':
            return get_model(Model_type::interpunctions, 3);
        case '_':
            return get_model(Model_type::interpunctions, 4);
        case '(':
            return get_model(Model_type::interpunctions, 5);
        case ')':
            return get_model(Model_type::interpunctions, 6);
        case '[':
            return get_model(Model_type::interpunctions, 7);
        case ']':
            return get_model(Model_type::interpunctions, 8);
        case '+':
            return get_model(Model_type::interpunctions, 9);
        case '-':
            return get_model(Model_type::interpunctions, 10);
        case '*':
            return get_model(Model_type::interpunctions, 11);
        case '/':
            return get_model(Model_type::interpunctions, 12);
        case '=':
            return get_model(Model_type::interpunctions, 13);
        case ' ':
            return get_model(Model_type::interpunctions, 14);
        }
        return nullptr;
    }

  private:
    Model numbers_s[10];
    Model numbers_b[10];
    Model numbers_b_thin[5];
    Model letters[26];
    Model icons[8];
    Model others[1];
    Model interpunctions[15];
};

#endif