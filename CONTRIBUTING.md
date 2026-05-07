# How We Work Together

This is our shared drone project. Both of us push code to the same place on GitHub,
so we need a few simple rules to keep things from getting messy.

---

## The Golden Rule

**Always pull before you start working.**

If you skip this and Dad pushed something since you last worked, git will complain
when you try to push. Save yourself the headache — just pull first.

```bash
git pull
```

---

## Daily Workflow

Every time you sit down to work on the drone, follow these steps:

```bash
# 1. Get the latest code from GitHub
git pull

# 2. Make your changes in VS Code / PlatformIO
# ... write code, test, experiment ...

# 3. Stage your changes
git add .

# 4. Commit with a message that says what you did
git commit -m "Add motor PWM init to flight controller"

# 5. Push to GitHub so Dad can see it
git push
```

---

## Writing Good Commit Messages

A commit message should finish the sentence: *"This commit will..."*

| Good ✅ | Not so good ❌ |
|--------|--------------|
| `Add joystick ADC reads to remote` | `stuff` |
| `Fix motor 3 PWM pin assignment` | `changes` |
| `Wire up ESP-NOW transmitter on remote` | `asdfgh` |

Short and specific. Future-you will thank present-you.

---

## If You Get a Conflict

A conflict happens when you and Dad both changed the same part of the same file.
Git will mark the file like this:

```
<<<<<<< HEAD
your version of the code
=======
Dad's version of the code
>>>>>>> main
```

Just pick the right version (or combine them), delete the `<<<<`, `====`, `>>>>` markers,
save the file, then:

```bash
git add .
git commit -m "Resolve conflict in main.cpp"
git push
```

When in doubt, ask Dad before deleting his code. 😄

---

## Branch Names (when we use them)

If you're trying something experimental that might break things, make a branch:

```bash
git checkout -b try-pid-tuning
# ... work on it ...
git push -u origin try-pid-tuning
```

When it's working and ready, we merge it into `main` together.

---

## Repo Structure

```
esp32-drone/
├── firmware/
│   ├── flight-controller/   ← code that runs on the drone
│   └── remote/              ← code that runs on the controller
├── docs/
│   ├── architecture.md      ← how the system is designed
│   └── bom.md               ← parts list
├── src/                     ← scratch / shared utilities
└── README.md
```

---

*Built by Spencer & [your name here] — a father/son engineering project.*
