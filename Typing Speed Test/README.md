# Typing Speed Test

A small terminal typing test written in C. It shows a sentence, times how long
you take to type it, and reports your time, words per minute and accuracy.

## Build and run

Needs GCC on Linux (or another POSIX system).

```bash
gcc typing-speed-test.c -o typing-speed-test
./typing-speed-test
```

## Usage

Type the sentence shown, exactly as written, and press Enter.

> **Note:** Matching is case and punctuation sensitive. Input is limited
> to 255 characters.

## Known limitations

- Only one fixed sentence.
- Words are compared by position, so a skipped or extra word makes the
  words after it count as wrong.

## Planned

- Random sentences
- Start the timer on first input
