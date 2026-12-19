
#include <stdio.h>
#include <stdlib.h>
#include "db_connect.h"

MYSQL *conn = NULL;

void connectDB(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed.\n");
        exit(1);
    }

    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            "YOUR_MYSQL_PASSWORD",
            "news_app_db",
            3306,
            NULL,
            0) == NULL)
    {
        printf("Database connection failed: %s\n",
               mysql_error(conn));

        mysql_close(conn);
        conn = NULL;
        exit(1);
    }

    printf("\nDatabase connected successfully!\n");
}

void closeDB(void)
{
    if (conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
    }
}
