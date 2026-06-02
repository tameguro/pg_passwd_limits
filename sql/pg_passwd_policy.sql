-- pg_passwd_policy regression tests
-- Requires shared_preload_libraries = '$libdir/pg_passwd_policy' and all policies enabled:
--   pg_passwd_policy.min_length = 8
--   pg_passwd_policy.max_length = 128
--   pg_passwd_policy.require_uppercase = on
--   pg_passwd_policy.require_lowercase = on
--   pg_passwd_policy.require_digits = on
--   pg_passwd_policy.require_special = on

-- Verify GUC parameters are loaded
SHOW pg_passwd_policy.min_length;
SHOW pg_passwd_policy.max_length;
SHOW pg_passwd_policy.require_uppercase;
SHOW pg_passwd_policy.require_lowercase;
SHOW pg_passwd_policy.require_digits;
SHOW pg_passwd_policy.require_special;

-- Too short (7 chars, need 8)
CREATE ROLE ppl_test1 WITH PASSWORD 'Abc!123';

-- Too long (129 chars, max 128)
CREATE ROLE ppl_test2 WITH PASSWORD 'Aa1!xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx';

-- No uppercase letter
CREATE ROLE ppl_test3 WITH PASSWORD 'abcd!1234';

-- No lowercase letter
CREATE ROLE ppl_test4 WITH PASSWORD 'ABCD!1234';

-- No digit
CREATE ROLE ppl_test5 WITH PASSWORD 'Abcdefgh!';

-- No special character
CREATE ROLE ppl_test6 WITH PASSWORD 'Abcde1234';

-- Valid password: meets all requirements
CREATE ROLE ppl_test7 WITH PASSWORD 'Str0ng!Pass';

-- Cleanup
DROP ROLE ppl_test7;
