
#ifndef DB_CONNECT_H
#define DB_CONNECT_H

#include <mysql.h>

extern MYSQL *conn;

void connectDB(void);
void closeDB(void);

#endif
