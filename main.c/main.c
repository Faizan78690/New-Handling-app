
#include <stdio.h>
#include "db_connect.h"
#include "news.h"

int main(void)
{
    printf("\n");
    printf("====================================\n");
    printf("       NEWS HEADLINES APP\n");
    printf("====================================\n");

    connectDB();

    menu();

    closeDB();

    printf("\nThank you for using News Headlines App!\n");

    return 0;
}
