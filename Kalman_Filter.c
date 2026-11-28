
#include <stdio.h>
#include <stdlib.h>

/* ==============================================
   SCALAR KALMAN FILTER
   Constant State Model
   With Automatic GNUplot Graph Generation
   ============================================== */
/* Kalman Filter Structure */

typedef struct
{
    double x;       // Estimated state
    double P;       // Estimation covariance
    double Q;       // Process noise variance
    double R;       // Measurement noise variance
    double K;       // Kalman Gain
} KalmanFilter;


/* ==============================================
   INITIALIZE KALMAN FILTER
   ============================================== */

void Kalman_Init(
    KalmanFilter *kf,
    double initial_estimate,
    double initial_P,
    double Q,
    double R)
{
    kf->x = initial_estimate;
    kf->P = initial_P;
    kf->Q = Q;
    kf->R = R;
    kf->K = 0.0;
}


/* ==============================================
   KALMAN FILTER UPDATE
   ============================================== */

double Kalman_Update(
    KalmanFilter *kf,
    double measurement,
    double *prediction,
    double *predicted_P,
    double *innovation)
{
    double x_pred;
    double P_pred;
    double residual;

    /* STEP 1: State Prediction */

    x_pred = kf->x;

    /* STEP 2: Covariance Prediction */

    P_pred = kf->P + kf->Q;

    /* STEP 3: Calculate Kalman Gain */

    kf->K = P_pred / (P_pred + kf->R);

    /* STEP 4: Calculate Innovation */

    residual = measurement - x_pred;

    /* STEP 5: Update State Estimate */

    kf->x = x_pred + kf->K * residual;

    /* STEP 6: Update Covariance */

    kf->P = (1.0 - kf->K) * P_pred;

    /* Return intermediate values */

    if (prediction != NULL)
        *prediction = x_pred;

    if (predicted_P != NULL)
        *predicted_P = P_pred;

    if (innovation != NULL)
        *innovation = residual;

    return kf->x;
}


/* ==============================================
   GENERATE GNUPLOT SCRIPT
   ============================================== */

int Generate_Gnuplot_Script(void)
{
    FILE *gp = fopen("kalman_plots.gp", "w");

    if (gp == NULL)
    {
        printf("Error: Could not create GNUplot script.\n");
        return 0;
    }

    fprintf(gp, "set datafile separator ','\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key outside\n");
    fprintf(gp, "set terminal pngcairo size 1200,700\n");

    /* GRAPH 1: Measurement vs Estimate */

    fprintf(gp, "\nset output 'graph1_estimation.png'\n");
    fprintf(gp, "set title 'Kalman Filter: Measurement vs Estimate'\n");
    fprintf(gp, "set xlabel 'Sample Number'\n");
    fprintf(gp, "set ylabel 'Temperature (C)'\n");

    fprintf(gp,
        "plot 'kalman_results.csv' using 1:2 "
        "with lines lw 2 title 'Actual', "
        "'kalman_results.csv' using 1:3 "
        "with points pt 7 title 'Measurement', "
        "'kalman_results.csv' using 1:7 "
        "with lines lw 2 title 'Kalman Estimate'\n");


    /* GRAPH 2: Kalman Gain */

    fprintf(gp, "\nset output 'graph2_kalman_gain.png'\n");
    fprintf(gp, "set title 'Kalman Gain vs Sample Number'\n");
    fprintf(gp, "set xlabel 'Sample Number'\n");
    fprintf(gp, "set ylabel 'Kalman Gain'\n");

    fprintf(gp,
        "plot 'kalman_results.csv' using 1:6 "
        "with linespoints lw 2 title 'Kalman Gain'\n");


    /* GRAPH 3: Covariance */

    fprintf(gp, "\nset output 'graph3_covariance.png'\n");
    fprintf(gp, "set title 'Estimation Covariance vs Sample Number'\n");
    fprintf(gp, "set xlabel 'Sample Number'\n");
    fprintf(gp, "set ylabel 'Covariance (P)'\n");

    fprintf(gp,
        "plot 'kalman_results.csv' using 1:9 "
        "with linespoints lw 2 title 'Covariance'\n");


    /* GRAPH 4: Innovation */

    fprintf(gp, "\nset output 'graph4_innovation.png'\n");
    fprintf(gp, "set title 'Innovation vs Sample Number'\n");
    fprintf(gp, "set xlabel 'Sample Number'\n");
    fprintf(gp, "set ylabel 'Innovation'\n");

    fprintf(gp,
        "plot 'kalman_results.csv' using 1:5 "
        "with linespoints lw 2 title 'Innovation'\n");


    /* Close GNUplot script */

    fprintf(gp, "\nunset output\n");

    fclose(gp);

    return 1;
}


/* ==============================================
   MAIN FUNCTION
   ============================================== */

int main(void)
{
    KalmanFilter kf;

    /* Sensor Measurements */

    double measurements[] =
    {
        10.8, 9.7, 10.4, 11.2, 9.9,
        10.1, 9.5, 10.6, 10.0, 10.3
    };

    /* Actual temperature for simulation reference */

    const double actual_value = 10.0;

    /* Number of measurements */

    int total_samples =
        (int)(sizeof(measurements) / sizeof(measurements[0]));

    /* ==========================================
       KALMAN FILTER PARAMETERS
       Change these values for experimentation
       ========================================== */

    double initial_estimate = 10.0;
    double initial_P = 4.0;

    double Q = 0.05;
    double R = 1.0;

    /* Intermediate variables */

    double estimate;
    double prediction;
    double predicted_P;
    double innovation;

    /* Initialize filter */

    if (Q < 0.0 || R <= 0.0 || initial_P < 0.0)
    {
        printf("Error: Invalid Kalman Filter parameters.\n");
        return EXIT_FAILURE;
    }

    Kalman_Init(
        &kf,
        initial_estimate,
        initial_P,
        Q,
        R
    );

    /* Open CSV file */

    FILE *file = fopen("kalman_results.csv", "w");

    if (file == NULL)
    {
        printf("Error: Could not create CSV file.\n");
        return EXIT_FAILURE;
    }

    /* CSV Header */

    fprintf(file,
        "Sample,Actual,Measurement,Prediction,"
        "Innovation,KalmanGain,Estimate,"
        "PredictedCovariance,Covariance\n");

    /* Terminal Output */

    printf("\n============================================\n");
    printf("       SCALAR KALMAN FILTER RESULTS\n");
    printf("============================================\n");

    printf("Initial Estimate : %.3f\n", initial_estimate);
    printf("Initial P        : %.3f\n", initial_P);
    printf("Process Noise Q  : %.3f\n", Q);
    printf("Measurement R    : %.3f\n", R);

    printf("--------------------------------------------\n");

    printf("Sample\tMeasure\tPredict\tGain\tEstimate\tP\n");

    printf("--------------------------------------------\n");


    // PROCESS SENSOR MEASUREMENTS

    for (int i = 0; i < total_samples; i++)
    {
        estimate = Kalman_Update(
            &kf,
            measurements[i],
            &prediction,
            &predicted_P,
            &innovation
        );

        /* Display results */

        printf("%d\t%.3f\t%.3f\t%.4f\t%.3f\t\t%.5f\n",
               i + 1,
               measurements[i],
               prediction,
               kf.K,
               estimate,
               kf.P);

        /* Save results to CSV */

        fprintf(file,
            "%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n",
            i + 1,
            actual_value,
            measurements[i],
            prediction,
            innovation,
            kf.K,
            estimate,
            predicted_P,
            kf.P);
    }

    fclose(file);

    // FINAL FILTER RESULTS
    printf("--------------------------------------------\n");

    printf("\nFINAL RESULTS\n");

    printf("Actual Value       : %.4f C\n", actual_value);
    printf("Final Estimate     : %.4f C\n", kf.x);
    printf("Final Covariance   : %.6f\n", kf.P);
    printf("Final Kalman Gain  : %.6f\n", kf.K);

    //AUTOMATIC GRAPH GENERATION

    printf("\nGenerating GNUplot script...\n");

    if (!Generate_Gnuplot_Script())
    {
        printf("Graph script generation failed.\n");
        return EXIT_FAILURE;
    }

    printf("GNUplot script created successfully.\n");

    printf("\nGenerating graphs...\n");

    int plot_status = system("gnuplot kalman_plots.gp");

    if (plot_status != 0)
    {
        printf("\nGNUplot execution failed.\n");
        printf("Check whether GNUplot is installed and in PATH.\n");
        printf("You can also execute: gnuplot kalman_plots.gp\n");
        return EXIT_FAILURE;
    }

    printf("\n============================================\n");
    printf("       PROJECT EXECUTION COMPLETED\n");
    printf("============================================\n");

    printf("CSV file       : kalman_results.csv\n");
    printf("Plot script    : kalman_plots.gp\n");
    printf("Graph 1        : graph1_estimation.png\n");
    printf("Graph 2        : graph2_kalman_gain.png\n");
    printf("Graph 3        : graph3_covariance.png\n");
    printf("Graph 4        : graph4_innovation.png\n");

    printf("\nAll graphs generated successfully!\n");

    return EXIT_SUCCESS;
}
