MODULE_big = pg_passwd_policy
OBJS = pg_passwd_policy.o

EXTENSION = pg_passwd_policy
DATA = pg_passwd_policy--1.0.sql

REGRESS = pg_passwd_policy
REGRESS_OPTS = --inputdir=.

# For running tests against the local dev cluster:
#   make installcheck PGPORT=5433 PGHOST=/tmp/pgtest PGUSER=vscode
# The server must have pg_passwd_policy configured in shared_preload_libraries
# and all password policy GUCs set (see README or postgresql.conf example).

PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
