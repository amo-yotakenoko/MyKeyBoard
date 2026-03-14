#include "KeyMatrix.h"

const int rows[] = {7, 8, 9};
const int numRows = sizeof(rows) / sizeof(rows[0]);

const int cols[] = {4, 5, 6};
const int numCols = sizeof(cols) / sizeof(cols[0]);

int matrix_values[3][3] = {0};

void KeyMatrix::setup()
{
    rowState = 0;

    for (int i = 0; i < numRows; i++)
    {
        pinMode(rows[i], OUTPUT);
        digitalWrite(rows[i], HIGH);
    }

    for (int i = 0; i < numCols; i++)
    {
        pinMode(cols[i], INPUT_PULLUP);
    }
}

void KeyMatrix::printMatrix()
{
    Serial.println("------");

    for (int r = 0; r < numRows; r++)
    {
        for (int c = 0; c < numCols; c++)
        {
            Serial.print(matrix_values[r][c]);
        }
        Serial.println();
    }
}

void KeyMatrix::loop()
{

    rowState++;
    rowState %= numRows;

    for (int r = 0; r < numRows; r++)
    {
        digitalWrite(rows[r], r == rowState ? LOW : HIGH);
    }

    for (int c = 0; c < numCols; c++)
    {

        int nowstate = digitalRead(cols[c]) == LOW;
        if (nowstate != matrix_values[rowState][c])
        {
            matrix_values[rowState][c] = nowstate;
            printMatrix();
        }
    }
}