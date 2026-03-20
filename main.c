
/* Processed by ecpg (18.1) */
/* These include files are added by the preprocessor */
#include <ecpglib.h>
#include <ecpgerrno.h>
#include <sqlca.h>
/* End of automatic include section */

#line 1 "main.pgc"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#line 1 "/Users/darya/include/sqlca.h"
#ifndef POSTGRES_SQLCA_H
#define POSTGRES_SQLCA_H

#ifndef PGDLLIMPORT
#if  defined(WIN32) || defined(__CYGWIN__)
#define PGDLLIMPORT __declspec (dllimport)
#else
#define PGDLLIMPORT
#endif							/* __CYGWIN__ */
#endif							/* PGDLLIMPORT */

#define SQLERRMC_LEN	150

#ifdef __cplusplus
extern "C"
{
#endif

struct sqlca_t
{
	char		sqlcaid[8];
	long		sqlabc;
	long		sqlcode;
	struct
	{
		int			sqlerrml;
		char		sqlerrmc[SQLERRMC_LEN];
	}			sqlerrm;
	char		sqlerrp[8];
	long		sqlerrd[6];
	/* Element 0: empty						*/
	/* 1: OID of processed tuple if applicable			*/
	/* 2: number of rows processed				*/
	/* after an INSERT, UPDATE or				*/
	/* DELETE statement					*/
	/* 3: empty						*/
	/* 4: empty						*/
	/* 5: empty						*/
	char		sqlwarn[8];
	/* Element 0: set to 'W' if at least one other is 'W'	*/
	/* 1: if 'W' at least one character string		*/
	/* value was truncated when it was			*/
	/* stored into a host variable.             */

	/*
	 * 2: if 'W' a (hopefully) non-fatal notice occurred
	 */	/* 3: empty */
	/* 4: empty						*/
	/* 5: empty						*/
	/* 6: empty						*/
	/* 7: empty						*/

	char		sqlstate[5];
};

struct sqlca_t *ECPGget_sqlca(void);

#ifndef POSTGRES_ECPG_INTERNAL
#define sqlca (*ECPGget_sqlca())
#endif

#ifdef __cplusplus
}
#endif

#endif

#line 5 "main.pgc"


void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int read_int() {
    char buf[64];
    read_line(buf, sizeof(buf));
    return atoi(buf);
}

double read_double() {
    char buf[64];
    read_line(buf, sizeof(buf));
    return atof(buf);
}

int sql_error(const char *msg) {
    if (sqlca.sqlcode < 0) {
        printf("\n%s\n", msg);
        printf("SQLCODE = %ld\n", sqlca.sqlcode);
        printf("SQLERRM = %s\n\n", sqlca.sqlerrm.sqlerrmc);
        { ECPGtrans(__LINE__, NULL, "rollback");}
#line 30 "main.pgc"

        return 1;
    }
    return 0;
}

void connect_db(const char *user, const char *password) {
    /* exec sql begin declare section */
         
         
    
#line 38 "main.pgc"
 char db_user [ 64 ] ;
 
#line 39 "main.pgc"
 char db_pass [ 64 ] ;
/* exec sql end declare section */
#line 40 "main.pgc"


    strcpy(db_user, user);
    strcpy(db_pass, password);

    { ECPGconnect(__LINE__, 0, "gym_db2" , db_user , db_pass , NULL, 0); }
#line 45 "main.pgc"

    if (sqlca.sqlcode != 0) {
        printf("Ошибка подключения к gym_db2\n");
        printf("SQLERRM = %s\n", sqlca.sqlerrm.sqlerrmc);
        exit(1);
    }

    { ECPGsetcommit(__LINE__, "off", NULL);}
#line 52 "main.pgc"

    printf("\nПодключение к gym_db2 успешно!\n");
}

int is_admin_user() {
    /* exec sql begin declare section */
         
    
#line 58 "main.pgc"
 int flag ;
/* exec sql end declare section */
#line 59 "main.pgc"


    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "select case when current_user = 'darya' or pg_has_role ( current_user , 'admin_role' , 'member' ) then 1 else 0 end", ECPGt_EOIT, 
	ECPGt_int,&(flag),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 66 "main.pgc"


    if (sqlca.sqlcode != 0) {
        { ECPGtrans(__LINE__, NULL, "rollback");}
#line 69 "main.pgc"

        return 0;
    }

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 73 "main.pgc"

    return flag;
}

void show_all_clients() {
    /* exec sql begin declare section */
         
         
         
         
         
         
    
#line 79 "main.pgc"
 int id ;
 
#line 80 "main.pgc"
 char full_name [ 128 ] ;
 
#line 81 "main.pgc"
 char membership_type [ 64 ] ;
 
#line 82 "main.pgc"
 char trainer_name [ 64 ] ;
 
#line 83 "main.pgc"
 int visits_per_week ;
 
#line 84 "main.pgc"
 double monthly_fee ;
/* exec sql end declare section */
#line 85 "main.pgc"


    /* declare cur_all cursor for select id , full_name , membership_type , trainer_name , visits_per_week , monthly_fee from clients order by id */
#line 90 "main.pgc"


    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "declare cur_all cursor for select id , full_name , membership_type , trainer_name , visits_per_week , monthly_fee from clients order by id", ECPGt_EOIT, ECPGt_EORT);}
#line 92 "main.pgc"

    if (sql_error("Ошибка открытия курсора")) return;

    printf("\n--------------------------------------------------------------------------------\n");
    printf("%-5s %-22s %-15s %-15s %-10s %-10s\n",
           "ID", "ФИО", "Абонемент", "Тренер", "Посещ.", "Оплата");
    printf("--------------------------------------------------------------------------------\n");

    while (1) {
        { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "fetch cur_all", ECPGt_EOIT, 
	ECPGt_int,&(id),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(full_name),(long)128,(long)1,(128)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(membership_type),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(trainer_name),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_int,&(visits_per_week),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_double,&(monthly_fee),(long)1,(long)1,sizeof(double), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 102 "main.pgc"


        if (sqlca.sqlcode == 100) break;

        if (sql_error("Ошибка чтения данных")) break;

        printf("%-5d %-22s %-15s %-15s %-10d %-10.2f\n",
               id, full_name, membership_type, trainer_name, visits_per_week, monthly_fee);
    }

    printf("--------------------------------------------------------------------------------\n");

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "close cur_all", ECPGt_EOIT, ECPGt_EORT);}
#line 114 "main.pgc"

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 115 "main.pgc"

}

void search_by_trainer() {
    /* exec sql begin declare section */
         
         
         
         
         
         
         
    
#line 120 "main.pgc"
 char trainer [ 64 ] ;
 
#line 121 "main.pgc"
 int id ;
 
#line 122 "main.pgc"
 char full_name [ 128 ] ;
 
#line 123 "main.pgc"
 char membership_type [ 64 ] ;
 
#line 124 "main.pgc"
 char trainer_name [ 64 ] ;
 
#line 125 "main.pgc"
 int visits_per_week ;
 
#line 126 "main.pgc"
 double monthly_fee ;
/* exec sql end declare section */
#line 127 "main.pgc"


    printf("Введите имя тренера: ");
    read_line(trainer, sizeof(trainer));

    ECPGset_var( 0, ( trainer ), __LINE__);\
 /* declare cur_search cursor for select id , full_name , membership_type , trainer_name , visits_per_week , monthly_fee from clients where trainer_name ilike $1  order by id */
#line 136 "main.pgc"

#line 136 "main.pgc"


    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "declare cur_search cursor for select id , full_name , membership_type , trainer_name , visits_per_week , monthly_fee from clients where trainer_name ilike $1  order by id", 
	ECPGt_char,(trainer),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 138 "main.pgc"

    if (sql_error("Ошибка открытия курсора поиска")) return;

    printf("\n--------------------------------------------------------------------------------\n");
    printf("%-5s %-22s %-15s %-15s %-10s %-10s\n",
           "ID", "ФИО", "Абонемент", "Тренер", "Посещ.", "Оплата");
    printf("--------------------------------------------------------------------------------\n");

    while (1) {
        { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "fetch cur_search", ECPGt_EOIT, 
	ECPGt_int,&(id),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(full_name),(long)128,(long)1,(128)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(membership_type),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(trainer_name),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_int,&(visits_per_week),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_double,&(monthly_fee),(long)1,(long)1,sizeof(double), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 148 "main.pgc"


        if (sqlca.sqlcode == 100) break;

        if (sql_error("Ошибка чтения результатов поиска")) break;

        printf("%-5d %-22s %-15s %-15s %-10d %-10.2f\n",
               id, full_name, membership_type, trainer_name, visits_per_week, monthly_fee);
    }

    printf("--------------------------------------------------------------------------------\n");

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "close cur_search", ECPGt_EOIT, ECPGt_EORT);}
#line 160 "main.pgc"

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 161 "main.pgc"

}

void add_client_menu() {
    /* exec sql begin declare section */
         
         
         
         
         
    
#line 166 "main.pgc"
 char full_name [ 128 ] ;
 
#line 167 "main.pgc"
 char membership_type [ 64 ] ;
 
#line 168 "main.pgc"
 char trainer_name [ 64 ] ;
 
#line 169 "main.pgc"
 int visits_per_week ;
 
#line 170 "main.pgc"
 double monthly_fee ;
/* exec sql end declare section */
#line 171 "main.pgc"


    printf("Введите ФИО: ");
    read_line(full_name, sizeof(full_name));

    printf("Введите тип абонемента: ");
    read_line(membership_type, sizeof(membership_type));

    printf("Введите имя тренера: ");
    read_line(trainer_name, sizeof(trainer_name));

    printf("Введите посещений в неделю: ");
    visits_per_week = read_int();

    printf("Введите месячную оплату: ");
    monthly_fee = read_double();

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "insert into clients ( full_name , membership_type , trainer_name , visits_per_week , monthly_fee ) values ( $1  , $2  , $3  , $4  , $5  )", 
	ECPGt_char,(full_name),(long)128,(long)1,(128)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(membership_type),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(trainer_name),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_int,&(visits_per_week),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_double,&(monthly_fee),(long)1,(long)1,sizeof(double), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 189 "main.pgc"


    if (sql_error("Ошибка при добавлении клиента")) return;

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 193 "main.pgc"

    printf("Клиент успешно добавлен.\n");
}

void update_client_menu() {
    /* exec sql begin declare section */
         
         
         
         
         
         
    
#line 199 "main.pgc"
 int id ;
 
#line 200 "main.pgc"
 char full_name [ 128 ] ;
 
#line 201 "main.pgc"
 char membership_type [ 64 ] ;
 
#line 202 "main.pgc"
 char trainer_name [ 64 ] ;
 
#line 203 "main.pgc"
 int visits_per_week ;
 
#line 204 "main.pgc"
 double monthly_fee ;
/* exec sql end declare section */
#line 205 "main.pgc"


    printf("Введите ID клиента: ");
    id = read_int();

    printf("Введите новое ФИО: ");
    read_line(full_name, sizeof(full_name));

    printf("Введите новый тип абонемента: ");
    read_line(membership_type, sizeof(membership_type));

    printf("Введите нового тренера: ");
    read_line(trainer_name, sizeof(trainer_name));

    printf("Введите новое количество посещений в неделю: ");
    visits_per_week = read_int();

    printf("Введите новую месячную оплату: ");
    monthly_fee = read_double();

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "update clients set full_name = $1  , membership_type = $2  , trainer_name = $3  , visits_per_week = $4  , monthly_fee = $5  where id = $6 ", 
	ECPGt_char,(full_name),(long)128,(long)1,(128)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(membership_type),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(trainer_name),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_int,&(visits_per_week),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_double,&(monthly_fee),(long)1,(long)1,sizeof(double), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_int,&(id),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 231 "main.pgc"


    if (sql_error("Ошибка при обновлении клиента")) return;

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 235 "main.pgc"

    printf("Клиент успешно обновлен.\n");
}

void delete_by_trainer_menu() {
    /* exec sql begin declare section */
         
    
#line 241 "main.pgc"
 char trainer_name [ 64 ] ;
/* exec sql end declare section */
#line 242 "main.pgc"


    printf("Введите имя тренера: ");
    read_line(trainer_name, sizeof(trainer_name));

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "delete from clients where trainer_name ilike $1 ", 
	ECPGt_char,(trainer_name),(long)64,(long)1,(64)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 248 "main.pgc"


    if (sql_error("Ошибка при удалении клиентов")) return;

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 252 "main.pgc"

    printf("Клиенты успешно удалены.\n");
}

void clear_clients_menu() {
    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "truncate table clients restart identity", ECPGt_EOIT, ECPGt_EORT);}
#line 257 "main.pgc"


    if (sql_error("Ошибка при очистке таблицы")) return;

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 261 "main.pgc"

    printf("Таблица clients очищена.\n");
}

void create_user_menu() {
    /* exec sql begin declare section */
         
         
         
         
         
    
#line 267 "main.pgc"
 char username [ 64 ] ;
 
#line 268 "main.pgc"
 char userpassword [ 64 ] ;
 
#line 269 "main.pgc"
 char rolename [ 64 ] ;
 
#line 270 "main.pgc"
 char sql1 [ 256 ] ;
 
#line 271 "main.pgc"
 char sql2 [ 256 ] ;
/* exec sql end declare section */
#line 272 "main.pgc"


    printf("Введите имя нового пользователя: ");
    read_line(username, sizeof(username));

    printf("Введите пароль: ");
    read_line(userpassword, sizeof(userpassword));

    printf("Введите роль (admin_role / guest_role): ");
    read_line(rolename, sizeof(rolename));

    snprintf(sql1, sizeof(sql1),
             "CREATE USER \"%s\" WITH PASSWORD '%s'",
             username, userpassword);

    snprintf(sql2, sizeof(sql2),
             "GRANT %s TO \"%s\"",
             rolename, username);

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_exec_immediate, sql1, ECPGt_EOIT, ECPGt_EORT);}
#line 291 "main.pgc"

    if (sql_error("Ошибка при создании пользователя")) return;

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_exec_immediate, sql2, ECPGt_EOIT, ECPGt_EORT);}
#line 294 "main.pgc"

    if (sql_error("Ошибка при выдаче роли")) return;

    { ECPGtrans(__LINE__, NULL, "commit");}
#line 297 "main.pgc"

    printf("Пользователь успешно создан.\n");
}

int main() {
    char user[64];
    char password[64];
    int choice;
    int admin;

    printf("Login: ");
    read_line(user, sizeof(user));

    printf("Password: ");
    read_line(password, sizeof(password));

    connect_db(user, password);
    admin = is_admin_user();

    while (1) {
        printf("\n================ МЕНЮ ================\n");
        printf("1. Показать всех клиентов\n");
        printf("2. Поиск по тренеру\n");

        if (admin) {
            printf("3. Добавить клиента\n");
            printf("4. Обновить клиента\n");
            printf("5. Удалить клиентов по тренеру\n");
            printf("6. Очистить таблицу\n");
            printf("7. Создать нового пользователя БД\n");
        }

        printf("0. Выход\n");
        printf("Ваш выбор: ");
        choice = read_int();

        if (choice == 0) {
            { ECPGdisconnect(__LINE__, "ALL");}
#line 334 "main.pgc"

            printf("Выход из программы.\n");
            return 0;
        }

        switch (choice) {
            case 1:
                show_all_clients();
                break;
            case 2:
                search_by_trainer();
                break;
            case 3:
                if (admin) add_client_menu(); else printf("Нет доступа.\n");
                break;
            case 4:
                if (admin) update_client_menu(); else printf("Нет доступа.\n");
                break;
            case 5:
                if (admin) delete_by_trainer_menu(); else printf("Нет доступа.\n");
                break;
            case 6:
                if (admin) clear_clients_menu(); else printf("Нет доступа.\n");
                break;
            case 7:
                if (admin) create_user_menu(); else printf("Нет доступа.\n");
                break;
            default:
                printf("Неверный пункт меню.\n");
        }
    }

    return 0;
}