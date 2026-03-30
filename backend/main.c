/* TradeBridge 9 - C Microservice Backend */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <microhttpd.h>
#include <libpq-fe.h>

PGconn *db_conn;

void init_database() {
    const char *conninfo = getenv("DATABASE_URL");
    if (!conninfo) conninfo = "host=localhost dbname=app_db user=appuser password=apppass";

    db_conn = PQconnectdb(conninfo);
    if (PQstatus(db_conn) != CONNECTION_OK) {
        fprintf(stderr, "Connection failed: %s\n", PQerrorMessage(db_conn));
        PQfinish(db_conn);
        exit(1);
    }

    const char *schema = "CREATE TABLE IF NOT EXISTS items ("
                        "id SERIAL PRIMARY KEY, "
                        "title VARCHAR(255) NOT NULL, "
                        "description TEXT, "
                        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP);";
    PGresult *res = PQexec(db_conn, schema);
    PQclear(res);
}

static enum MHD_Result handle_request(void *cls, struct MHD_Connection *conn,
                                     const char *url, const char *method,
                                     const char *version, const char *upload_data,
                                     size_t *upload_data_size, void **con_cls) {
    const char *response = "{\"status\": \"ok\", \"service\": \"TradeBridge 9\"}";
    struct MHD_Response *mhd_response = MHD_create_response_from_buffer(
        strlen(response), (void *)response, MHD_RESPMEM_PERSISTENT);
    MHD_add_response_header(mhd_response, "Content-Type", "application/json");
    MHD_add_response_header(mhd_response, "Access-Control-Allow-Origin", "*");
    enum MHD_Result ret = MHD_queue_response(conn, MHD_HTTP_OK, mhd_response);
    MHD_destroy_response(mhd_response);
    return ret;
}

int main() {
    init_database();
    struct MHD_Daemon *daemon = MHD_start_daemon(
        MHD_USE_SELECT_INTERNALLY, 8080, NULL, NULL,
        &handle_request, NULL, MHD_OPTION_END);

    if (!daemon) return 1;
    printf("TradeBridge 9 server running on port 8080\n");
    getchar();
    MHD_stop_daemon(daemon);
    PQfinish(db_conn);
    return 0;
}
