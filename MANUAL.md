# User Manual

The Student Information System (SIS) is a command-line application.
Every command runs inside the application container and talks to the
PostgreSQL container over the private `sis-net` network.

Start the system first:

```bash
./scripts/start.sh
```

## Commands

### Add a student

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

All five options are required.

### List students

```bash
./sis list
```

```
ID      NAME           SURNAME        DEPT      EMAIL
1001    Ali            Yilmaz         CSE       ali@school.edu
1 student(s)
```

### Update a student

Only the given fields are changed:

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis update --id 1001 --dept EEE --surname Kaya
```

### Delete a student

```bash
./sis delete --id 1001
```

### Help

```bash
./sis --help
```

## Input rules

| Field | Rule |
|---|---|
| `--id` | Positive number, at most 9 digits, unique |
| `--name`, `--surname` | Not empty, at most 50 characters, no digits |
| `--dept` | Not empty, at most 20 characters |
| `--email` | Valid format (`name@domain.tld`), unique |

## Exit codes

| Code | Meaning | Example |
|---|---|---|
| 0 | Success | Student added |
| 1 | Invalid input or command | `--id abc`, bad email, unknown option |
| 2 | Database error | Database not reachable |
| 3 | Not found | `delete --id 9999` |
| 4 | Duplicate | Same ID or email already exists |

## Transactions

Every add, update and delete runs in a database transaction.
If anything fails, the transaction is **rolled back** and nothing is saved.

## Logs

All operations and errors are written to `logs/sis.log`:

```
[2026-12-17 19:16:47] [INFO] Transaction committed: added 1 student(s)
[2026-12-17 19:16:48] [ERROR] Transaction rolled back: duplicate ID or email
```

Errors are also printed on the screen.

## Management scripts

| Script | Description |
|---|---|
| `./scripts/start.sh` | Start everything (safe to run many times) |
| `./scripts/status.sh` | Show containers, network, volume, database and image status |
| `./scripts/test.sh` | Run 19 unit and integration tests |
| `./scripts/stop.sh` | Stop containers and network, **keep data** |
| `./scripts/reset.sh` | Remove everything, **including all data** |
| `./scripts/push.sh v1.0` | Push the image to Docker Hub |

## Example session

```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis add --id 1002 --name Ayse --surname Demir --dept EEE --email ayse@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1002
./sis list
./scripts/stop.sh
```
