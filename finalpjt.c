#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>

void accendingorder(int subfcount, int sortedarray[][subfcount]);
int quartileddatasetsorting(int subfcount, int sortedarray[][subfcount], float quartileddataset[][subfcount], float Q1[], float Q3[], int *count);
void regressionanalysis(int subfcount, int final_data_set[][subfcount], int final_data_set_p[][subfcount], char item[][20], float a[], float b[]);

int main()
{
    int fcount = 0;

    FILE *fp;
    fp = fopen("salesrecords.txt", "r");
    if (fp == NULL)
    {
        printf("#Error404/ReadingFile/salesrecords_failed_to_read!");
        return 1;
    }

    fscanf(fp, "%*[^\n]\n");               // Skip the first header again.
    while (fscanf(fp, "%*[^\n]\n") != EOF) // Counting number of rows present in file
    {
        fcount++;
    }

    rewind(fp); // it redirect the file reading from the top again.

    int subfcount = ((fcount) / 5); // Data present in each segment
    int quantity[fcount];

    fscanf(fp, "%*[^\n]\n"); // Skip the first header again.
    for (int i = 0; i < fcount; i++)
    {
        fscanf(fp, "%*s %*[^0-9] %d", &quantity[i]);
    }

    char filereaditem[20];
    int fileqty;

    struct organizeddataset
    {
        char item[5][20];
        int **item_array;
    };
    // Data input in item list
    struct organizeddataset data;
    data.item_array = malloc(5 * sizeof(int *));
    if (data.item_array == NULL)
    {
        printf("Memory allocation fail/1st structure#!");
        return 1;
    }
    for (int i = 0; i < 5; i++)
    {
        data.item_array[i] = malloc(subfcount * sizeof(int));
        if (data.item_array[i] == NULL)
        {
            printf("Memory allocation fail/2nd structure#!/run structure error:%d", i);
            return 1;
        };
    }

    strcpy(data.item[0], "Burger");
    strcpy(data.item[1], "Pizza");
    strcpy(data.item[2], "Hotdog");
    strcpy(data.item[3], "Sandwich");
    strcpy(data.item[4], "Shawarma");

    fscanf(fp, "%*[^\n]\n"); // Skip the first header again.
    int count[5] = {0};
    for (int i = 0; i <= 4; i++)
    {
        rewind(fp);
        fscanf(fp, "%*[^\n]\n"); // Skip the first header again.
        for (int j = 0; j < fcount; j++)
        {
            fscanf(fp, "%*s %[^0-9] %d", filereaditem, &fileqty);

            if (strlen(filereaditem) > 0)
            {
                filereaditem[strlen(filereaditem) - 1] = '\0';
            }

            if (strcmp(data.item[i], filereaditem) == 0 && count[i] < subfcount)
            {
                data.item_array[i][count[i]] = fileqty;
                count[i]++;
            }
        }
    }

    fclose(fp);

    int final_data_set[5][subfcount]; // final array of the data set
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < subfcount; j++)
        {
            final_data_set[i][j] = data.item_array[i][j];
        }
    }

    int sum[5];
    int sortedarray[5][subfcount];
    float quartileddataset[5][subfcount];

    for (int a = 0; a < 5; a++) // Calculating arithmetic sum of the data set
    {
        sum[a] = 0;
        for (int b = 0; b < subfcount; b++)
        {
            sum[a] = sum[a] + final_data_set[a][b];
            sortedarray[a][b] = final_data_set[a][b];
        }
    }

    accendingorder(subfcount, sortedarray); // Function Declaration ... 1

    // Quartiles and fenching
    float Q1[5];
    float Q2[5];
    float Q3[5];
    float IQR[5];
    float lowerfencechecking[5];
    float lowerfence[5];
    float upperfence[5];

    float positionQ1 = 0.25 * (subfcount + 1);
    float positionQ2 = 0.50 * (subfcount + 1);
    float positionQ3 = 0.75 * (subfcount + 1);

    float multiplierQ1 = (float)(positionQ1) - (int)(positionQ1);
    float multiplierQ2 = (float)(positionQ2) - (int)(positionQ2);
    float multiplierQ3 = (float)(positionQ3) - (int)(positionQ3);
    for (int i = 0; i < 5; i++)
    {
        Q1[i] = sortedarray[i][(int)(floor(positionQ1) - 1)] + multiplierQ1 * (sortedarray[i][(int)(ceil(positionQ1) - 1)] - sortedarray[i][(int)(floor(positionQ1) - 1)]);
        Q2[i] = sortedarray[i][(int)(floor(positionQ2) - 1)] + multiplierQ2 * (sortedarray[i][(int)(ceil(positionQ2) - 1)] - sortedarray[i][(int)(floor(positionQ2) - 1)]);
        Q3[i] = sortedarray[i][(int)(floor(positionQ3) - 1)] + multiplierQ3 * (sortedarray[i][(int)(ceil(positionQ3) - 1)] - sortedarray[i][(int)(floor(positionQ3) - 1)]);

        IQR[i] = Q3[i] - Q1[i];

        lowerfencechecking[i] = Q1[i] - 1.5 * IQR[i];
        lowerfence[i] = (lowerfencechecking[i] >= 0) ? lowerfencechecking[i] : 0.0f;
        upperfence[i] = Q3[i] + 1.5 * IQR[i];
    }

    // New dataset Q1-Q3 ranged
    // Calculating arithmetic(trimmed) mean
    float q1sumq3[5] = {0};
    int counted[5] = {0};
    int *pcounted = counted;

    quartileddatasetsorting(subfcount, sortedarray, quartileddataset, Q1, Q3, pcounted); // Function Declaration ... 2 and return storing

    for (int a = 0; a < 5; a++) // Calculating arithmetic average of the quartiled set
    {
        for (int b = 0; b < counted[a]; b++)
        {
            q1sumq3[a] = q1sumq3[a] + quartileddataset[a][b];
        }
    }

    float xbar[5] = {0};
    for (int a = 0; a < 5; a++) // Calculating arithmetic average of the quartiled set
    {
        xbar[a] = (q1sumq3[a] / (float)(counted[a]));
    }

    // Defining Standard Deviation
    float numeratorSD[5];
    float mean[5];

    for (int a = 0; a < 5; a++)
    {
        mean[a] = (float)(sum[a]) / (float)(subfcount);
    }

    for (int a = 0; a < 5; a++)
    {
        numeratorSD[a] = 0;
        for (int b = 0; b < subfcount; b++)
        {
            numeratorSD[a] = numeratorSD[a] + pow((sortedarray[a][b] - mean[a]), 2);
        }
    }

    float SD[5];

    for (int a = 0; a < 5; a++)
    {
        SD[a] = sqrtf(numeratorSD[a] / (subfcount-1));
    }

    // Skewness
    float numeratorsk[5];

    float skewness[5];

    for (int i = 0; i < 5; i++)
    {
        numeratorsk[i] = 0;
        for (int j = 0; j < subfcount; j++)
        {
            numeratorsk[i] = numeratorsk[i] + (pow((sortedarray[i][j] - mean[i]), 3));
        }
    }

    for (int i = 0; i < 5; i++)
    {
        skewness[i] = ((float)(subfcount)*numeratorsk[i]) / ((float)(subfcount - 1) * (float)(subfcount - 2) * pow(SD[i], 3));
    }

    // Reading another file for prepared amount to illustrate regression
    FILE *fp2;

    fp2 = fopen("preprecords.txt", "r");
    if (fp2 == NULL)
    {
        printf("#Error404/ReadingFile/preprecords_failed_to_read!");
        return 1;
    }

    char filereaditem_p[20];
    int fileqty_p;

    struct organizeddataset_prep
    {
        char item_p[5][20];
        int **item_array_p;
    };
    // Data input in item list for prepared ones
    struct organizeddataset_prep data_p;
    data_p.item_array_p = malloc(5 * sizeof(int *));
    if (data_p.item_array_p == NULL)
    {
        printf("Memory allocation fail/1st structure#!");
        return 1;
    }
    for (int i = 0; i < 5; i++)
    {
        data_p.item_array_p[i] = malloc(subfcount * sizeof(int));
        if (data_p.item_array_p[i] == NULL)
        {
            printf("Memory allocation fail/2nd structure#!/run structure error:%d", i);
            return 1;
        };
    }

    strcpy(data_p.item_p[0], "Burger");
    strcpy(data_p.item_p[1], "Pizza");
    strcpy(data_p.item_p[2], "Hotdog");
    strcpy(data_p.item_p[3], "Sandwich");
    strcpy(data_p.item_p[4], "Shawarma");

    int count_p[5] = {0};

    fscanf(fp2, "%*[^\n]\n");
    for (int i = 0; i <= 4; i++)
    {
        rewind(fp2);
        fscanf(fp2, "%*[^\n]\n"); // Skip the first header again.
        for (int j = 0; j < fcount; j++)
        {
            fscanf(fp2, "%*s %[^0-9] %d", filereaditem_p, &fileqty_p);

            if (strlen(filereaditem_p) > 0)
            {
                filereaditem_p[strlen(filereaditem_p) - 1] = '\0';
            }

            if (strcmp(data_p.item_p[i], filereaditem_p) == 0 && count_p[i] < subfcount)
            {
                data_p.item_array_p[i][count_p[i]] = fileqty_p;
                count_p[i]++;
            }
        }
    }

    fclose(fp2);

    // Creating file
    char filename[100];
    FILE *fpr[5];

    for (int i = 0; i < 5; i++)
    {
        sprintf(filename, "regressiondatasetfor%s.txt", data.item[i]);

        fpr[i] = fopen(filename, "w");
        if (fpr[i] == NULL)
        {
            printf("#Error404/CreatingFile/%sFile/Regressionfile_failed_to_create!", data.item[i]);
            return 1;
        }

        for (int j = 0; j < subfcount; j++)
        {
            fprintf(fpr[i], "%d %d\n", data_p.item_array_p[i][j], data.item_array[i][j]);
        }

        fclose(fpr[i]);
    }
    // Preparation data set (array type)
    int final_data_set_p[5][subfcount]; // final array of the data set
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < subfcount; j++)
        {
            final_data_set_p[i][j] = data_p.item_array_p[i][j];
        }
    }

    float a[5], b[5];
    regressionanalysis(subfcount, final_data_set, final_data_set_p, data.item, a, b); // Function Declaration ... 3

    // GNU-Plot-Plotting Regression Graph
    FILE *gnuplot;
    gnuplot = popen("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\"", "w");
    if (gnuplot == NULL)
    {
        fprintf(stderr, "GNUPLOT Error404/Terminal Error in C\n");
        return 1;
    }
    for (int i = 0; i < 5; i++)
    {
        fprintf(gnuplot, "set title '%s-Regression Plot'\n", data.item[i]);
        fprintf(gnuplot, "set xrange [0:%d]\n", (data_p.item_array_p[i][subfcount - 1] + 5));
        fprintf(gnuplot, "set yrange [0:%d]\n", (data.item_array[i][subfcount - 1] + 5));
        fprintf(gnuplot, "set grid\n");
        fprintf(gnuplot, "set xlabel 'Prepared Records per day-units'\n");
        fprintf(gnuplot, "set ylabel 'Sales Records per day-units'\n");
        fprintf(gnuplot, "f(x) = %f + %f*x\n", a[i], b[i]);
        fprintf(gnuplot, "set terminal pdfcairo size 15cm,10cm\n");
        fprintf(gnuplot, "set output '%s.pdf'\n", data.item[i]);
        fprintf(gnuplot, "plot 'regressiondatasetfor%s.txt' using 1:2 with dots title 'Regression-data' lc rgb 'blue' , f(x) with lines title 'Regression-Line' lc rgb 'red'\n", data.item[i]);
        fprintf(gnuplot, "set output\n");
        fflush(gnuplot);
    }
    pclose(gnuplot);

    Sleep(2);

    // Explanation

    FILE *tex;
    tex = fopen("report.tex", "w");
    if (tex == NULL)
    {
        printf("#Error404 / WritingFile / reportfile_failed_to_generate!");
        return 1;
    }

    fprintf(tex, "\\documentclass{article}\n"
                 "\\usepackage{graphicx}\n"
                 "\\usepackage[a4paper,margin=1in]{geometry}\n"
                 "\\begin{document}\n");
    fprintf(tex, "\\title{Report Presentation}\n"
                 "\\maketitle\n");
    fprintf(tex, "\\begin{center}\n"
                 "\\large \\textbf{Inventory Report}\\\\\n"
                 "\\hrule\n""\\vspace{0.5cm}\n"
                 "\\end{center}\n");

        for (int i = 0; i < 5; i++)
    {
        fprintf(tex, "\\section{||Forecasting - %s||}\n", data.item[i]);
        fprintf(tex, "Average Daily                          : %.2f\\\\\n", (ceil)(mean[i]));
        fprintf(tex, "Forecasted Sales Ratio                 : %.2f - %.2f\\\\\n", (ceil)((mean[i] - SD[i])), (ceil)((mean[i] + SD[i])));
        fprintf(tex, "Forecasted Sales Ratio(Average Day)    : %.2f - %.2f\\\\\n", (ceil)(xbar[i] - SD[i]), (ceil)(xbar[i] + SD[i]));
        fprintf(tex, "Forecasted Sales Ratio(Super Days)     : %.2f\\\\\n", (ceil)(upperfence[i]));
        fprintf(tex, "Highest Sale in a Day                  : %d\\\\\n", (ceil)(sortedarray[i][subfcount - 1]));
        fprintf(tex, "The regression for %s is: $y = %.3f + %.3fx$ \\\\\n",
                data.item[i], a[i], b[i]);
        fprintf(tex, "\\begin{figure}[h]\n"
                     "\\centering\n"
                     "\\includegraphics[width=0.8\\textwidth]{%s.pdf}\n"
                     "\\caption{Regression Analysis for %s}\n"
                     "\\end{figure}\n",
                data.item[i],data.item[i]);

        if (skewness[i] > 0)
        {
            fprintf(tex, "Due to the skewness presented %f,We can predict that the %s is in high sales spike\\\\\n", skewness[i], data.item[i]);
        }
        else if (skewness[i] < 0)
        {
            fprintf(tex, "Due to the skewness presented %f,We can predict that the item %s is in  low sales drop\\\\\n", skewness[i], data.item[i]);
        }
        else if (skewness[i] == 0)
        {
            fprintf(tex, "Due to the skewness presented %f,We can predict that the item %s is in balanced state\\\\\n", skewness[i], data.item[i]);
        }

        fprintf(tex,"\\newpage\n");
    }

    fprintf(tex,"\\end{document}\n");
    fclose(tex);

    system("pdflatex -interaction=nonstopmode report.tex > nul");
    system("start report.pdf");

    // Heap-fixing due to memory allocation (1)
    for (int i = 0; i < 5; i++)
    {
        free(data_p.item_array_p[i]);
    }
    free(data_p.item_array_p);

    // Heap-fixing due to memory allocation (2)
    for (int i = 0; i < 5; i++)
    {
        free(data.item_array[i]);
    }
    free(data.item_array);


    return 0;
}

// Sorting the dataset in assending order:
void accendingorder(int subfcount, int sortedarray[][subfcount]) // Checked!
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < subfcount; j++)
        {
            for (int k = j + 1; k < subfcount; k++)
            {
                if (sortedarray[i][j] > sortedarray[i][k])
                {
                    int temp = sortedarray[i][j];
                    sortedarray[i][j] = sortedarray[i][k];
                    sortedarray[i][k] = temp;
                }
            }
        }
    }
}
// Establishing a new dataset based on Q1-Q2 range:
int quartileddatasetsorting(int subfcount, int sortedarray[][subfcount], float quartileddataset[][subfcount], float Q1[], float Q3[], int *count) // checked!
{

    for (int i = 0; i < 5; i++)
    {
        count[i] = 0;
        for (int j = 0; j < subfcount; j++)
        {
            if (sortedarray[i][j] >= Q1[i] && sortedarray[i][j] <= Q3[i])
            {
                quartileddataset[i][count[i]] = sortedarray[i][j];
                count[i]++;
            }
        }
    }
    return 0;
}
// Calculating regression parameters
void regressionanalysis(int subfcount, int final_data_set[][subfcount], int final_data_set_p[][subfcount], char item[][20], float a[], float b[]) // Checked!
{
    float x[5], y[5], xy[5], x2[5];
    for (int i = 0; i < 5; i++) // Calculating  observation for regression
    {
        x[i] = 0;
        y[i] = 0;
        xy[i] = 0;
        x2[i] = 0;
        for (int j = 0; j < subfcount; j++)
        {

            x[i] = x[i] + final_data_set_p[i][j];
            y[i] = y[i] + final_data_set[i][j];
            xy[i] = xy[i] + ((float)(final_data_set[i][j]) * (float)(final_data_set_p[i][j]));
            x2[i] = x2[i] + pow((float)(final_data_set_p[i][j]), 2);
        }
    }

    for (int i = 0; i < 5; i++) // Calculating regression parameter-b
    {
        b[i] = ((subfcount * xy[i]) - x[i] * y[i]) / ((subfcount * x2[i]) - pow(x[i], 2));
    }

    for (int i = 0; i < 5; i++) // Calculating regression parameter-a
    {
        a[i] = (y[i] / subfcount) - b[i] * (x[i] / subfcount);
    }
}
