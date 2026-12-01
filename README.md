# CIS165_Lab9-
# Reverse an Array In Place

**Course section:** CIS-165-B030

## Program

`reverse_array.cpp` fills an integer array with random values, displays it, reverses the same array in place by swapping opposite ends, and displays it again.

- `SIZE = 10` (number of elements)
- `MIN = 1` and `MAX = 100` (random values are whole numbers from 1 to 100, inclusive). The exercise does not give a range, so I chose this one.

## How to compile and run

I ran the program in OnlineGDB with the language set to C++17 and clicked Run.

To run it with g++ instead:

```
g++ -std=c++17 -Wall -Wextra reverse_array.cpp -o reverse_array
./reverse_array
```

## Initial plan

My first plan, written before coding:

- **Constants:** `SIZE` for the array size (10), and `MIN` (1) and `MAX` (100) for the random range.
- **Populate:** Seed `rand()` once with the current time using `srand`, then use a `for` loop to fill the array with random numbers from 1 to 100.
- **Reverse:** My first idea was to use another variable (like `count`) to grab the last number in the array and set it equal to the first number. I did not know how to stop in the middle.
- **Output:** Print the array with a `for` loop, then print it again after the reversal.

**Revision after feedback:** Setting the first element equal to the last one would overwrite the first value, so both ends would end up with the same number. I changed the plan to swap each pair using a `temp` variable. The loop uses a counter `i` starting at 0 and swaps `numbers[i]` with `numbers[SIZE - 1 - i]`. It runs while `i < SIZE / 2`, so it stops at the midpoint and does not undo itself.

## Tests

For the fixed-data tests, I temporarily replaced the random population with a fixed array and changed `SIZE` as listed. I left the reversal loop unchanged. The expected results were worked out before running.

| # | Starting data | Expected result | Actual output | Match? |
|---|---------------|-----------------|---------------|--------|
| 1 | `[1,4,9,16,9,7,4,9,11]` (SIZE 9) | `[11,9,4,7,9,16,9,4,1]` | `[11,9,4,7,9,16,9,4,1]` | Yes |
| 2 | `[1,2,3,4]` (SIZE 4) | `[4,3,2,1]` | `[4,3,2,1]` | Yes |
| 3 | `[5]` (SIZE 1) | `[5]` | `[5]` | Yes |
| 4 | `[4,5,6,8,2,9,11,22,7,1]` (SIZE 10) | `[1,7,22,11,9,2,8,6,5,4]` | `[1,7,22,11,9,2,8,6,5,4]` | Yes |
| 5 | `[3,-2,3,7,-2,0]` (SIZE 6, repeated and negative values) | `[0,-2,7,3,-2,3]` | `[0,-2,7,3,-2,3]` | Yes |
| 6 | Final random run, original: `[96,23,4,65,12,46,35,64,86,25]` | `[25,86,64,35,46,12,65,4,23,96]` | `[25,86,64,35,46,12,65,4,23,96]` | Yes |

**Test 6 check:** I wrote the expected reverse from the printed original array, then compared each position (position 1: 96 and 25, position 2: 23 and 86, and so on). Every position was the mirror of the original.

**Corrections:** I changed `+ 1` to `+ MIN` in the random formula so the range still works if `MIN` changes. I also added "Before" and "After" labels and used the same print format for both arrays so the output is easier to read.

**Restored after testing:** I changed `SIZE` back to 10 and put the random population loop back. The final source uses `rand()` and swaps. I ran the final version again before the final commit.

## Explanation

**How do you pair the left and right indices, and where does your loop stop?**
The left index is `i` and the right index is `SIZE - 1 - i`. For `i = 0`, the pair is the first and last elements. For `i = 1`, it is the second and second-to-last, and so on. The loop runs while `i < SIZE / 2`, so it stops at the middle. If it kept going, it would swap everything back to the original order.

**Trace the first two swaps in the nine-element example.**
Start: `[1,4,9,16,9,7,4,9,11]`. `SIZE / 2` is 4, so the loop makes 4 swaps.
- `i = 0`: swap index 0 and index 8. `temp = 1`, then `numbers[0] = 11`, then `numbers[8] = 1`. The array is `[11,4,9,16,9,7,4,9,1]`.
- `i = 1`: swap index 1 and index 7. `temp = 4`, then `numbers[1] = 9`, then `numbers[7] = 4`. The array is `[11,9,9,16,9,7,4,4,1]`.

**How is changing the array different from printing it backward?**
Printing backward only reads the values in a different order. The array stays the same in memory. My program swaps the values, so the array itself changes, and printing it forward afterward shows the reversed order.

**How did you check odd length, even length, and a single-element array?**
For odd length I used the nine-element example. The middle element (index 4) is never swapped and stays in place. For even length I used `[1,2,3,4]` with `SIZE` 4, which makes 2 swaps. For a single element I used `[5]` with `SIZE` 1, where `SIZE / 2` is 0, so no swaps happen and the array stays `[5]`.
