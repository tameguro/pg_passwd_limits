# pg_passwd_limits

PostgreSQL のユーザーパスワードにポリシーを適用する拡張機能。  
`CREATE ROLE` / `ALTER ROLE` 時に平文パスワードをバリデートし、ポリシーに違反した場合はエラーを返す。

## 要件

- PostgreSQL 16
- gcc、make、postgresql-server-dev-16

## インストール

```bash
make
sudo make install
```

## 設定

### 1. `postgresql.conf` に追加

```conf
shared_preload_libraries = '$libdir/pg_passwd_limits'

# 以下は任意。設定しない項目はチェック無効（デフォルト）
pg_passwd_limits.min_length     = 8
pg_passwd_limits.max_length     = 128
pg_passwd_limits.require_uppercase = on
pg_passwd_limits.require_lowercase = on
pg_passwd_limits.require_digits    = on
pg_passwd_limits.require_special   = on
```

### 2. PostgreSQL を再起動

`shared_preload_libraries` の変更はサーバー再起動が必要。

```bash
pg_ctl restart -D /path/to/data
```

### 3. パラメータ変更の反映（再起動不要）

パスワードポリシーの各パラメータは `pg_ctl reload` または `SELECT pg_reload_conf()` で即時反映される。

```bash
pg_ctl reload -D /path/to/data
```

## パラメータ一覧

| パラメータ | 型 | デフォルト | 説明 |
|---|---|---|---|
| `pg_passwd_limits.min_length` | integer | `0` | パスワードの最小文字数。`0` で無効 |
| `pg_passwd_limits.max_length` | integer | `0` | パスワードの最大文字数。`0` で無効 |
| `pg_passwd_limits.require_uppercase` | boolean | `off` | 英大文字（A-Z）を1文字以上必須にする |
| `pg_passwd_limits.require_lowercase` | boolean | `off` | 英小文字（a-z）を1文字以上必須にする |
| `pg_passwd_limits.require_digits` | boolean | `off` | 数字（0-9）を1文字以上必須にする |
| `pg_passwd_limits.require_special` | boolean | `off` | 大文字・小文字・数字以外の文字を1文字以上必須にする |

## 動作例

```sql
-- 以下の設定が有効な場合
-- min_length=8, require_uppercase=on, require_digits=on, require_special=on

-- NG: 7文字（短すぎる）
CREATE ROLE alice WITH PASSWORD 'Abc!123';
-- ERROR:  password is too short
-- DETAIL:  Password must be at least 8 characters long.

-- NG: 大文字なし
CREATE ROLE alice WITH PASSWORD 'abcd!1234';
-- ERROR:  password must contain at least one uppercase letter

-- NG: 数字なし
CREATE ROLE alice WITH PASSWORD 'Abcdefgh!';
-- ERROR:  password must contain at least one digit

-- NG: 記号なし
CREATE ROLE alice WITH PASSWORD 'Abcde1234';
-- ERROR:  password must contain at least one special character

-- OK: 全条件クリア
CREATE ROLE alice WITH PASSWORD 'Str0ng!Pass';
```

## 注意事項

- **平文パスワードのみ**チェック対象。MD5 や SCRAM でハッシュ済みのパスワードはスキップされる。
- 既存ユーザーのパスワードは変更されない。本拡張機能は `CREATE ROLE` / `ALTER ROLE` 実行時にのみ適用される。
- `check_password_hook` を使った他の拡張機能（`passwordcheck` など）と共存可能。

## テスト

テスト用 PostgreSQL クラスタを用意し、`shared_preload_libraries` と全パラメータを設定したうえで実行:

```bash
make installcheck PGPORT=5433 PGHOST=/tmp/pgtest PGUSER=vscode
```
