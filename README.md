# Pomodoro cli app

## building

```bash
make
```

## usage

```bash
./mypomodoro <focus_time[minutes]> <rest_time[minutes]> <optional:number_of_cycles>
```

### Examples


```bash
# 40 minutes focus and 7 minutes rest, will run until the user stop it.
./my-pomodoro 40 7
```

```bash
# 15 minutes focus and 5 minutes rest, it will loop 4 times [ total time of 1 hour ].
./my-pomodoro 15 5 4
```


## Focus time

```bash
🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅
🍅 🍅 🍅 🍅 🍅   Pomodoro   app   🍅 🍅 🍅 🍅 🍅
🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅






    💪 💪    It is now time to focus   💪 💪

                     9min 45s




🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅
```

## Rest time

```bash
🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅
🍅 🍅 🍅 🍅 🍅   Pomodoro   app   🍅 🍅 🍅 🍅 🍅
🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅






    😌 😌    It is now time to rest    😌 😌

                     4min 59s




🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅
```

## Future work

- Make it responsive to the terminal size

- Make the alarm sound configurable, allowing custom .mp3 files

- Create a minimalist mode, with no emojis.

- Allow the focus/rest messages to be customized
