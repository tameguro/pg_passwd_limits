MODULE_big = pg_passwd_limits
OBJS = pg_passwd_limits.o

EXTENSION = pg_passwd_limits
DATA = pg_passwd_limits--1.0.sql

REGRESS = pg_passwd_limits
REGRESS_OPTS = --inputdir=.

# For running tests against the local dev cluster:
#   make installcheck PGPORT=5433 PGHOST=/tmp/pgtest PGUSER=vscode
# The server must have pg_passwd_limits configured in shared_preload_libraries
# and all password policy GUCs set (see README or postgresql.conf example).

PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
