#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
x=/Applications/XAMPP/xamppfiles
db="$HOME/Documents/Codex/.ccc181-lab5-db"
[ -d "$db/data/mysql" ] || { echo "Lab 5 local database directory missing. See docs/TESTING.md."; exit 1; }
db_ready() {
    "$x/bin/mysqladmin" --no-defaults --socket="$db/mysql.sock" -u "$(id -un)" ping >/dev/null 2>&1
}
if ! db_ready; then
    (umask 077
    exec "$x/sbin/mysqld" --no-defaults --basedir="$x" --datadir="$db/data" --socket="$db/mysql.sock" --pid-file="$db/server.pid" --skip-networking --log-error="$db/server.log") &
    for i in {1..40}; do
        if db_ready; then break; fi
        sleep 0.25
    done
    db_ready || { echo "Database failed to start. Check $db/server.log"; exit 1; }
fi
if [ "${1:-}" != "--db-only" ]; then
    exec php artisan serve --host=127.0.0.1 --port=8000 --tries=1
fi
