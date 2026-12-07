# Lettergrams Solver

This is a solver for the [Lettergrams](https://puzzlist.com/lettergrams/) daily puzzle game.

Given a daily puzzle as input, it generates the arrangement with the maximum possible score.

## Usage

1. Install [Bazel](https://bazel.build/install) and [just](https://github.com/casey/just) (optional)

2. Write the puzzle in `lettergrams/res/level.txt`.

```
_ = regular square (non-bonus)
l = double letter
w = double word
L = triple letter
W = triple word
```

3. To solve: `just run`

On the example puzzle (from day 242), it generates this solution:

```
_ _ O V A
_ _ _ I S
_ _ N O H
_ R U L Y
_ _ _ _ _
Score: 98
```

