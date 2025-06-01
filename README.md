Summary
-------
This repository contains our programming assignment 2 code : see https://www.or.uni-bonn.de/lectures/ss25/cd_ex/p02.pdf.

Compilation
-------
If `cmake` is available, you can compile the program using the following command in the root directory of the project.
```
cmake . && make net-models
```

Usage
-----
```
./net-models instance_file
```

Mathematical details
--------------------

**Bounding box** : The half-perimeter of the smallest bounding axis-aligned rectangle.

$$BB(N) = \left( \max_{p \in N} x(p) - \min_{p \in N} x(p) + \max_{p \in N} y(p) - \min_{p \in N} y(p) \right)$$

$BB(n)$ can clearly be computed in $O(n)$ time by finding minima and maxima of the coordinates.

**Clique** : The sum of the distances between all pairs of points divided by $|N|-1$.

$$CLIQUE(N) = \frac{1}{|N|-1} \sum_{\{p, q\} \in N} |x(p) - x(q)| + |y(p) - y(q)|$$

$CLIQUE(N)$ can be computed naively with this formula in $O(n^2)$ time by iterating over all pairs of points.

But we want to compute it in $O(n \log n)$ time.

First note that we can compute x and y coordinates separately.

For each coordinates (say x here) :

1. Sort the points by their x coordinate : $x(p_0) \le ... \le x(p_{|N|-1})$.
2. Add each distances $x(p_{i}) - x(p_{i-1})$ to the total length THE RIGHT NUMBER OF TIMES :
   - The distance $x(p_{i}) - x(p_{i-1})$ is needed in the path $p_j<->p_{j'}$ for all $j$ and $j'$ such that $0 \le j < i \le j' < |N|$.
   - There are $i(|N|-i)$ such pairs, so we add $i(|N|-i)(x(p_{i}) - x(p_{i-1}))$ to the total length.

**Star** : The sum of the distances between all points and a center point $c$.

$$STAR(N) = min \left\{ \sum_{p \in N} |x(p) - x(c)| + |y(p) - y(c)| \, : \, c \in \mathbb{R}^2 \right\}$$

As clique, we can compute x and y coordinates separately.

For each coordinates (say x here) :

We want to minimize the function $f(x) = \sum_{p \in N} |x(p) - x|$, which is differentiable for $x \notin \{x(p) \, : \, p \in N\}$.

For such a point $x$, $f'(x) = \sum_{p \in N} sign(x - x(p)) = |\{ p \in N \, : \, x(p) < x \}| - |\{ p \in N \, : \, x(p) > x \}|$.

So f is minimized at the **median** of the x coordinates.

We can find the median coordinates in $O(n \log n)$ time by sorting the points by their x coordinate and by their y coordinate, then taking the middle point (or the average of the two middle points if $|N|$ is even).

Then we can compute the star value in $O(n)$ time by iterating over all points and summing the distances to the median.

Formatting
----------
If you do not want to worry about formatting at all, you might want to use an automatic formatting tool, for example `clang-format`.
A possible `.clang-format` is provided (change it if you want).
Usage (if it is not integrated into your editor/IDE anyway) for all files is
```
clang-format -i src/*
```

Static analysis
---------------
Static analysis can give you useful advice on improvements on your code.
For example, you can use `clang-tidy` with the provided `.clang-tidy` (which gives quite a lot of hints, you can also modify this).
First, you have to setup a compilation database using `cmake`:
```
cmake . -DCMAKE_EXPORT_COMPILE_COMMANDS=1
```

Then, usage for all files is
```
clang-tidy src/*
```
