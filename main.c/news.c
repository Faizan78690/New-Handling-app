
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "db_connect.h"
#include "news.h"

#define INPUT_SIZE 1000

static void readInput(const char *message, char *value, int size)
{
    printf("%s", message);

    if (fgets(value, size, stdin) != NULL)
    {
        value[strcspn(value, "\n")] = '\0';
    }
}

static void escapeInput(const char *input, char *output)
{
    mysql_real_escape_string(conn, output, input,
                             (unsigned long)strlen(input));
}

static int getCategoryId(const char *name)
{
    char escaped[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 2 + 200];

    escapeInput(name, escaped);

    sprintf(query,
            "INSERT IGNORE INTO categories(category_name) VALUES('%s')",
            escaped);

    if (mysql_query(conn, query) != 0)
    {
        printf("Category error: %s\n", mysql_error(conn));
        return 0;
    }

    sprintf(query,
            "SELECT category_id FROM categories WHERE category_name='%s'",
            escaped);

    if (mysql_query(conn, query) != 0)
        return 0;

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(result);

    int id = row ? atoi(row[0]) : 0;

    mysql_free_result(result);
    return id;
}

static int getInterestId(const char *name)
{
    char escaped[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 2 + 200];

    escapeInput(name, escaped);

    sprintf(query,
            "INSERT IGNORE INTO interests(interest_name) VALUES('%s')",
            escaped);

    if (mysql_query(conn, query) != 0)
    {
        printf("Interest error: %s\n", mysql_error(conn));
        return 0;
    }

    sprintf(query,
            "SELECT interest_id FROM interests WHERE interest_name='%s'",
            escaped);

    if (mysql_query(conn, query) != 0)
        return 0;

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(result);

    int id = row ? atoi(row[0]) : 0;

    mysql_free_result(result);
    return id;
}

static void displayResults(const char *query)
{
    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve records.\n");
        return;
    }

    MYSQL_ROW row;
    int count = 0;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("\n========================================\n");
        printf("News ID       : %s\n", row[0] ? row[0] : "");
        printf("Headline      : %s\n", row[1] ? row[1] : "");
        printf("Interest      : %s\n", row[2] ? row[2] : "");
        printf("Category      : %s\n", row[3] ? row[3] : "");
        printf("News Details  : %s\n", row[4] ? row[4] : "");
        printf("Reported By   : %s\n", row[5] ? row[5] : "");
        printf("Reported Date : %s\n", row[6] ? row[6] : "");
        printf("Published Date: %s\n", row[7] ? row[7] : "");
        count++;
    }

    if (count == 0)
        printf("\nNo news records found.\n");
    else
        printf("\nTotal news records: %d\n", count);

    mysql_free_result(result);
}

void addNews(void)
{
    char headline[INPUT_SIZE];
    char interest[INPUT_SIZE];
    char category[INPUT_SIZE];
    char details[INPUT_SIZE];
    char reporter[INPUT_SIZE];
    char reportedDate[20];
    char publishedDate[20];

    char eHeadline[INPUT_SIZE * 2 + 1];
    char eDetails[INPUT_SIZE * 2 + 1];
    char eReporter[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 5 + 1000];

    int categoryId, interestId;

    printf("\n========== ADD NEWS ==========\n");

    readInput("Enter News Headline: ", headline, sizeof(headline));
    readInput("Enter Interest: ", interest, sizeof(interest));
    readInput("Enter Category: ", category, sizeof(category));
    readInput("Enter News Details: ", details, sizeof(details));
    readInput("Enter Reported By: ", reporter, sizeof(reporter));
    readInput("Enter Reported Date (YYYY-MM-DD): ",
              reportedDate, sizeof(reportedDate));
    readInput("Enter Published Date (YYYY-MM-DD): ",
              publishedDate, sizeof(publishedDate));

    if (strlen(headline) == 0 || strlen(interest) == 0 ||
        strlen(category) == 0 || strlen(details) == 0 ||
        strlen(reportedDate) == 0 || strlen(publishedDate) == 0)
    {
        printf("\nRequired fields cannot be empty.\n");
        return;
    }

    categoryId = getCategoryId(category);
    interestId = getInterestId(interest);

    if (categoryId == 0 || interestId == 0)
    {
        printf("Unable to save category or interest.\n");
        return;
    }

    escapeInput(headline, eHeadline);
    escapeInput(details, eDetails);
    escapeInput(reporter, eReporter);

    snprintf(query, sizeof(query),
        "INSERT INTO news "
        "(headline, interest_id, category_id, news_details, "
        "reported_by, reported_date, published_date) "
        "VALUES('%s', %d, %d, '%s', '%s', '%s', '%s')",
        eHeadline, interestId, categoryId, eDetails,
        eReporter, reportedDate, publishedDate);

    if (mysql_query(conn, query) == 0)
    {
        printf("\nNews added successfully!\n");
        printf("News ID: %llu\n",
               (unsigned long long)mysql_insert_id(conn));
    }
    else
    {
        printf("\nError adding news: %s\n", mysql_error(conn));
    }
}

void viewAllNews(void)
{
    printf("\n========== ALL NEWS ==========\n");

    displayResults(
        "SELECT n.news_id, n.headline, i.interest_name, "
        "c.category_name, n.news_details, n.reported_by, "
        "n.reported_date, n.published_date "
        "FROM news n "
        "JOIN interests i ON n.interest_id=i.interest_id "
        "JOIN categories c ON n.category_id=c.category_id "
        "ORDER BY n.published_date DESC, n.news_id DESC"
    );
}

void searchByHeadline(void)
{
    char input[INPUT_SIZE];
    char escaped[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 2 + 1500];

    readInput("\nEnter headline to search: ", input, sizeof(input));
    escapeInput(input, escaped);

    snprintf(query, sizeof(query),
        "SELECT n.news_id, n.headline, i.interest_name, "
        "c.category_name, n.news_details, n.reported_by, "
        "n.reported_date, n.published_date "
        "FROM news n "
        "JOIN interests i ON n.interest_id=i.interest_id "
        "JOIN categories c ON n.category_id=c.category_id "
        "WHERE n.headline LIKE '%%%s%%'", escaped);

    displayResults(query);
}

void searchByCategory(void)
{
    char input[INPUT_SIZE];
    char escaped[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 2 + 1500];

    readInput("\nEnter category: ", input, sizeof(input));
    escapeInput(input, escaped);

    snprintf(query, sizeof(query),
        "SELECT n.news_id, n.headline, i.interest_name, "
        "c.category_name, n.news_details, n.reported_by, "
        "n.reported_date, n.published_date "
        "FROM news n "
        "JOIN interests i ON n.interest_id=i.interest_id "
        "JOIN categories c ON n.category_id=c.category_id "
        "WHERE c.category_name='%s'", escaped);

    displayResults(query);
}

void searchByInterest(void)
{
    char input[INPUT_SIZE];
    char escaped[INPUT_SIZE * 2 + 1];
    char query[INPUT_SIZE * 2 + 1500];

    readInput("\nEnter interest: ", input, sizeof(input));
    escapeInput(input, escaped);

    snprintf(query, sizeof(query),
        "SELECT n.news_id, n.headline, i.interest_name, "
        "c.category_name, n.news_details, n.reported_by, "
        "n.reported_date, n.published_date "
        "FROM news n "
        "JOIN interests i ON n.interest_id=i.interest_id "
        "JOIN categories c ON n.category_id=c.category_id "
        "WHERE i.interest_name='%s'", escaped);

    displayResults(query);
}

void searchByDate(void)
{
    char date[20];
    char query[2000];

    readInput("\nEnter Published Date (YYYY-MM-DD): ",
              date, sizeof(date));

    snprintf(query, sizeof(query),
        "SELECT n.news_id, n.headline, i.interest_name, "
        "c.category_name, n.news_details, n.reported_by, "
        "n.reported_date, n.published_date "
        "FROM news n "
        "JOIN interests i ON n.interest_id=i.interest_id "
        "JOIN categories c ON n.category_id=c.category_id "
        "WHERE n.published_date='%s' "
        "ORDER BY n.news_id DESC", date);

    displayResults(query);
}

void updateNews(void)
{
    char input[INPUT_SIZE];
    char headline[INPUT_SIZE];
    char interest[INPUT_SIZE];
    char category[INPUT_SIZE];
    char details[INPUT_SIZE];
    char reporter[INPUT_SIZE];
    char reportedDate[20];
    char publishedDate[20];

    char eHeadline[INPUT_SIZE * 2 + 1];
    char eDetails[INPUT_SIZE * 2 + 1];
    char eReporter[INPUT_SIZE * 2 + 1];

    char query[INPUT_SIZE * 5 + 1500];

    int id, categoryId, interestId;

    readInput("\nEnter News ID to update: ", input, sizeof(input));
    id = atoi(input);

    if (id <= 0)
    {
        printf("Invalid News ID.\n");
        return;
    }

    readInput("Enter New Headline: ", headline, sizeof(headline));
    readInput("Enter New Interest: ", interest, sizeof(interest));
    readInput("Enter New Category: ", category, sizeof(category));
    readInput("Enter New News Details: ", details, sizeof(details));
    readInput("Enter Reported By: ", reporter, sizeof(reporter));
    readInput("Enter Reported Date (YYYY-MM-DD): ",
              reportedDate, sizeof(reportedDate));
    readInput("Enter Published Date (YYYY-MM-DD): ",
              publishedDate, sizeof(publishedDate));

    if (strlen(headline) == 0 || strlen(interest) == 0 ||
        strlen(category) == 0 || strlen(details) == 0 ||
        strlen(reportedDate) == 0 || strlen(publishedDate) == 0)
    {
        printf("Required fields cannot be empty.\n");
        return;
    }

    categoryId = getCategoryId(category);
    interestId = getInterestId(interest);

    if (categoryId == 0 || interestId == 0)
    {
        printf("Unable to update category or interest.\n");
        return;
    }

    escapeInput(headline, eHeadline);
    escapeInput(details, eDetails);
    escapeInput(reporter, eReporter);

    snprintf(query, sizeof(query),
        "UPDATE news SET headline='%s', interest_id=%d, "
        "category_id=%d, news_details='%s', reported_by='%s', "
        "reported_date='%s', published_date='%s' "
        "WHERE news_id=%d",
        eHeadline, interestId, categoryId, eDetails,
        eReporter, reportedDate, publishedDate, id);

    if (mysql_query(conn, query) == 0)
    {
        if (mysql_affected_rows(conn) > 0)
            printf("\nNews updated successfully!\n");
        else
            printf("\nNo record changed. Check the News ID or entered values.\n");
    }
    else
    {
        printf("Update error: %s\n", mysql_error(conn));
    }
}

void deleteNews(void)
{
    char input[INPUT_SIZE];
    char query[200];

    readInput("\nEnter News ID to delete: ", input, sizeof(input));

    int id = atoi(input);

    if (id <= 0)
    {
        printf("Invalid News ID.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM news WHERE news_id=%d", id);

    if (mysql_query(conn, query) == 0)
    {
        if (mysql_affected_rows(conn) > 0)
            printf("\nNews deleted successfully!\n");
        else
            printf("\nNews ID not found.\n");
    }
    else
    {
        printf("Delete error: %s\n", mysql_error(conn));
    }
}

void menu(void)
{
    char input[20];
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("         NEWS HEADLINES APP\n");
        printf("====================================\n");
        printf("1. Add News\n");
        printf("2. View All News\n");
        printf("3. Search by Headline\n");
        printf("4. Search by Category\n");
        printf("5. Search by Interest\n");
        printf("6. Search by Published Date\n");
        printf("7. Update News\n");
        printf("8. Delete News\n");
        printf("9. Exit\n");
        printf("====================================\n");

        readInput("Enter your choice: ", input, sizeof(input));
        choice = atoi(input);

        switch (choice)
        {
            case 1:
                addNews();
                break;

            case 2:
                viewAllNews();
                break;

            case 3:
                searchByHeadline();
                break;

            case 4:
                searchByCategory();
                break;

            case 5:
                searchByInterest();
                break;

            case 6:
                searchByDate();
                break;

            case 7:
                updateNews();
                break;

            case 8:
                deleteNews();
                break;

            case 9:
                printf("\nExiting News Headlines App...\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 9);
}
