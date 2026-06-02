#include "postgres.h"
#include "commands/user.h"
#include "fmgr.h"
#include "utils/guc.h"

#include <ctype.h>
#include <limits.h>

PG_MODULE_MAGIC;

static int  min_length = 0;
static int  max_length = 0;
static bool require_uppercase = false;
static bool require_lowercase = false;
static bool require_digits = false;
static bool require_special = false;

static check_password_hook_type prev_check_password_hook = NULL;

static void
pg_passwd_policy_check(const char *username, const char *shadow_pass,
					   PasswordType password_type, Datum validuntil_time,
					   bool validuntil_null)
{
	int		len;
	bool	has_upper = false;
	bool	has_lower = false;
	bool	has_digit = false;
	bool	has_special = false;

	if (prev_check_password_hook)
		prev_check_password_hook(username, shadow_pass, password_type,
								 validuntil_time, validuntil_null);

	if (password_type != PASSWORD_TYPE_PLAINTEXT)
		return;

	len = strlen(shadow_pass);

	if (min_length > 0 && len < min_length)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password is too short"),
				 errdetail("Password must be at least %d characters long.", min_length)));

	if (max_length > 0 && len > max_length)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password is too long"),
				 errdetail("Password must be at most %d characters long.", max_length)));

	for (int i = 0; i < len; i++)
	{
		unsigned char c = (unsigned char) shadow_pass[i];

		if (isupper(c))
			has_upper = true;
		else if (islower(c))
			has_lower = true;
		else if (isdigit(c))
			has_digit = true;
		else
			has_special = true;
	}

	if (require_uppercase && !has_upper)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password must contain at least one uppercase letter")));

	if (require_lowercase && !has_lower)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password must contain at least one lowercase letter")));

	if (require_digits && !has_digit)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password must contain at least one digit")));

	if (require_special && !has_special)
		ereport(ERROR,
				(errcode(ERRCODE_INVALID_PARAMETER_VALUE),
				 errmsg("password must contain at least one special character")));
}

void
_PG_init(void)
{
	DefineCustomIntVariable("pg_passwd_policy.min_length",
							"Minimum password length (0 = disabled).",
							NULL,
							&min_length,
							0, 0, INT_MAX,
							PGC_SIGHUP,
							0,
							NULL, NULL, NULL);

	DefineCustomIntVariable("pg_passwd_policy.max_length",
							"Maximum password length (0 = disabled).",
							NULL,
							&max_length,
							0, 0, INT_MAX,
							PGC_SIGHUP,
							0,
							NULL, NULL, NULL);

	DefineCustomBoolVariable("pg_passwd_policy.require_uppercase",
							 "Require at least one uppercase letter.",
							 NULL,
							 &require_uppercase,
							 false,
							 PGC_SIGHUP,
							 0,
							 NULL, NULL, NULL);

	DefineCustomBoolVariable("pg_passwd_policy.require_lowercase",
							 "Require at least one lowercase letter.",
							 NULL,
							 &require_lowercase,
							 false,
							 PGC_SIGHUP,
							 0,
							 NULL, NULL, NULL);

	DefineCustomBoolVariable("pg_passwd_policy.require_digits",
							 "Require at least one digit.",
							 NULL,
							 &require_digits,
							 false,
							 PGC_SIGHUP,
							 0,
							 NULL, NULL, NULL);

	DefineCustomBoolVariable("pg_passwd_policy.require_special",
							 "Require at least one special character.",
							 NULL,
							 &require_special,
							 false,
							 PGC_SIGHUP,
							 0,
							 NULL, NULL, NULL);

	MarkGUCPrefixReserved("pg_passwd_policy");

	prev_check_password_hook = check_password_hook;
	check_password_hook = pg_passwd_policy_check;
}
