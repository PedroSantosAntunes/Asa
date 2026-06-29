#include <string>
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;
using Matrix3D = std::vector<std::vector<std::vector<int>>>;
using Matrix2D = std::vector<std::vector<int>>;
using Array = std::vector<int>;

// enquanto preenche a celula usa um vetor de boolenas para ver se guardou o valor
// variaveis globais

int operacao(Matrix2D matrix, int n1, int n2)
{
    return matrix[n1 - 1][n2 - 1];
}

void calculateCell(Matrix2D matrix, Matrix3D &values_table, Matrix3D &division_table, int line, int column)
{
    int value;
    int size = matrix.size();
    std::vector<bool> jaTa(size, false);
    for (int idx = column; idx > line; idx--)
    {
        for (auto n1 : values_table[line][idx - 1])
        {
            for (auto n2 : values_table[idx][column])
            {
                value = operacao(matrix, n1, n2);
                if (int(values_table[line][column].size()) == size)
                {
                    return;
                }
                if (!jaTa[value - 1])
                {
                    values_table[line][column].push_back(value);
                    division_table[line][column].push_back(idx);
                    jaTa[value - 1] = true;
                }
            }
        }
    }
    return;
}

Matrix3D resizeDownPart(Matrix3D division_table, int first_row, int first_collumn)
{

    division_table.erase(division_table.begin(), division_table.begin() + first_row);

    for (auto &row : division_table)
    {
        row.erase(row.begin(), row.begin() + first_collumn);
    }
    return division_table;
}

Matrix3D resizeUpPart(Matrix3D division_table, int last_row, int last_collumn)
{
    division_table.erase(division_table.begin() + last_row, division_table.end());
    for (auto &row : division_table)
    {
        row.erase(row.begin() + last_collumn, row.end());
    }

    return division_table;
}

string group_by_indices(Array separation_indices, Array equation, int start, int end)
{
    string out, left, rigth;
    if (start == end)
    {
        return to_string(equation[start]);
    }

    if (separation_indices.empty())
    {
        for (int i = start; i <= end; ++i)
        {
            out += to_string(equation[i]);
            if (i != end)
            {
                out += " ";
            }
        }
        return out;
    }
    if (separation_indices[0] < start || end < separation_indices[0])
    {
        Array new_separation(separation_indices.begin() + 1, separation_indices.end());
        return group_by_indices(new_separation, equation, start, end);
    }
    Array new_separation(separation_indices.begin() + 1, separation_indices.end());
    left = group_by_indices(new_separation, equation, start, separation_indices[0] - 1);
    rigth = group_by_indices(new_separation, equation, separation_indices[0], end);
    return "(" + left + " " + rigth + ")";
}

void calculateSeparations(Array &separation_indices, Matrix3D &sub_division_table, int case_index)
{
    int n1_idx, n2_idx;
    int case_count = 0;
    int size = sub_division_table.size() - 1;
    Matrix3D new_sub_table;

    separation_indices.push_back(sub_division_table[0].back()[case_index]);

    for (int line = size; line > 0; line--)
    {
        n1_idx = 0;
        for (auto n1 : sub_division_table[0][line - 1])
        {
            n2_idx = 0;
            for (auto n2 : sub_division_table[line][size])
            {
                if (case_count == case_index)
                {
                    if (n1 != 0)
                    {
                        new_sub_table = resizeUpPart(sub_division_table, line, line);
                        calculateSeparations(separation_indices, new_sub_table, n1_idx);
                    }
                    if (n2 != 0)
                    {
                        new_sub_table = resizeDownPart(sub_division_table, line, line);
                        calculateSeparations(separation_indices, new_sub_table, n2_idx);
                    }
                    if (n1 == 0 && n2 == 0)
                    {
                        return;
                    }
                    return;
                }
                case_count++;
                n2_idx++;
            }
            n1_idx++;
        }
    }

    return;
}

string parentisa()
{
    int size_matrix, equation_length;
    int result, temp;
    Matrix2D matrix;
    Array equation, separation_indices;
    string result_string;

    if (scanf("%d %d", &size_matrix, &equation_length) != 2)
        return "";
    matrix.resize(size_matrix, std::vector<int>(size_matrix));
    equation.resize(equation_length);

    for (int i = 0; i < size_matrix; i++)
    {
        for (int j = 0; j < size_matrix; j++)
        {
            if (scanf("%d", &matrix[i][j]) != 1)
                return "";
        }
    }
    for (int i = 0; i < equation_length; i++)
    {
        if (scanf("%d", &equation[i]) != 1)
            return "";
    }
    if (scanf("%d", &result) != 1)
        return "";

    Matrix3D values_table(equation_length, std::vector<std::vector<int>>(equation_length, std::vector<int>()));
    Matrix3D division_table(equation_length, std::vector<std::vector<int>>(equation_length, std::vector<int>()));

    for (int i = 0; i < equation_length; i++)
    {
        values_table[i][i].push_back(equation[i]);
        division_table[i][i].push_back(0);
    }

    for (int i = 1; i < equation_length; i++)
    {
        for (int j = 0; j < equation_length - i; j++)
        {
            int y = j + i;
            calculateCell(matrix, values_table, division_table, j, y);
        }
    }

    temp = 0;
    for (int value : values_table[0].back())
    {
        if (value == result)
        {
            calculateSeparations(separation_indices, division_table, temp);
            result_string = group_by_indices(separation_indices, equation, 0, equation_length - 1);
            return result_string;
        }
        temp++;
    }
    return "";
}

int main()
{
    string out;
    out = parentisa();
    if (!out.empty())
    {
        printf("1\n");
        printf("%s\n", out.c_str());
        return 0;
    }
    printf("0\n");
    return 0;
}
