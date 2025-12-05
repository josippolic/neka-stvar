/*
TEKST ZADATKA I TEST CASEOVI: https://github.com/emanuelkufrin/tvz_c-2023/blob/8e1758dff62200e0fb85c9d59919ad2d29e44cba/tekstovi%20i%20test%20caseovi/%5B5%5DTo%C4%8Dke%201.PDF
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>

#define MAX_TOCKI 150
#define EPS 1e-12

double udaljenost(double x1, double y1, double x2, double y2)
{
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

/* Compute intersection of lines defined by point pairs (x1,y1)-(x2,y2) and (x3,y3)-(x4,y4).
   Uses general-line form A*x + B*y + C = 0 to avoid slope/infinite issues.
   Prints intersection as "Ts(x.xx, y.yy)\n" or a simple message when no unique intersection exists. */
void sjeciste_from_points(double x1, double y1, double x2, double y2,
    double x3, double y3, double x4, double y4)
{
    /* Line 1: A1*x + B1*y + C1 = 0 */
    double A1 = y1 - y2;
    double B1 = x2 - x1;
    double C1 = x1 * y2 - x2 * y1;

    /* Line 2: A2*x + B2*y + C2 = 0 */
    double A2 = y3 - y4;
    double B2 = x4 - x3;
    double C2 = x3 * y4 - x4 * y3;

    double D = A1 * B2 - A2 * B1;

    if (fabs(D) < EPS)
    {
        /* Lines are parallel or coincident */
        /* Check coincidence by testing proportionality of coefficients */
        if (fabs(A1 * C2 - A2 * C1) < EPS && fabs(B1 * C2 - B2 * C1) < EPS)
        {
            /* Coincident */
            printf("Lines coincide\n");
        }
        else
        {
            /* Parallel distinct */
            printf("Lines are parallel (no unique intersection)\n");
        }
        return;
    }

    double x = (B1 * C2 - B2 * C1) / D;
    double y = (C1 * A2 - A1 * C2) / D;

    printf("Ts(%.2f, %.2f)\n", x, y);
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    if (n < 2)
    {
        /* Not enough points to form two segments */
        return 0;
    }

    if (n > MAX_TOCKI)
        n = MAX_TOCKI;

    double tocke[MAX_TOCKI][2];
    for (int i = 0; i < n; i++)
    {
        if (scanf("%lf %lf", &tocke[i][0], &tocke[i][1]) != 2)
        {
            /* malformed input — stop */
            return 0;
        }
    }

    double najudaljeniji = 0.0;
    double najblizi = DBL_MAX;

    double p1x = 0.0, p1y = 0.0, p2x = 0.0, p2y = 0.0;
    double p3x = 0.0, p3y = 0.0, p4x = 0.0, p4y = 0.0;
    int found_farthest = 0;
    int found_nearest = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            double trenutna_udaljenost = udaljenost(tocke[i][0], tocke[i][1], tocke[j][0], tocke[j][1]);

            if (!found_farthest || trenutna_udaljenost > najudaljeniji)
            {
                najudaljeniji = trenutna_udaljenost;
                p1x = tocke[i][0];
                p1y = tocke[i][1];
                p2x = tocke[j][0];
                p2y = tocke[j][1];
                found_farthest = 1;
            }
            /* ignore identical points (distance == 0) when searching for nearest */
            if (trenutna_udaljenost > EPS && (!found_nearest || trenutna_udaljenost < najblizi))
            {
                najblizi = trenutna_udaljenost;
                p3x = tocke[i][0];
                p3y = tocke[i][1];
                p4x = tocke[j][0];
                p4y = tocke[j][1];
                found_nearest = 1;
            }
        }
    }

    if (!found_farthest || !found_nearest)
    {
        /* Not enough distinct point pairs to produce both segments */
        return 0;
    }

    sjeciste_from_points(p1x, p1y, p2x, p2y, p3x, p3y, p4x, p4y);

    return 0;
}