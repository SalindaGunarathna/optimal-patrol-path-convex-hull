# Mathematical Explanation

## 1. Problem Reduction

The factory floor contains `N` axis-aligned rectangular machines. A closed polygonal patrol path must enclose every rectangle and must not pass through the interior of any rectangle. The required output is the minimum possible length of such a path.

The problem statement gives the key geometric property:

```text
The optimal path is the boundary of the convex hull of all rectangle corners.
```

Therefore, the original rectangle problem is reduced to a point-set convex hull problem. Each rectangle is converted into its four corner points. The convex hull of all generated points is then computed, and the perimeter of that hull is reported as the answer.

## 2. Rectangle To Point Transformation

Each rectangle is given by two opposite corners:

```text
x1 y1 x2 y2
```

Since the two corners may be given in any order, the rectangle is first normalized:

```text
left   = min(x1, x2)
right  = max(x1, x2)
bottom = min(y1, y2)
top    = max(y1, y2)
```

The four rectangle corners are then:

```text
(left, bottom)
(left, top)
(right, bottom)
(right, top)
```

For `N` rectangles, at most `4N` points are generated. With `N <= 2 * 10^5`, the maximum number of points is `8 * 10^5`.

## 3. Correctness Justification

Every feasible patrol path must enclose every rectangle. Therefore, it must also enclose all four corners of every rectangle.

Each rectangle is a convex shape. If a convex region contains the four corners of an axis-aligned rectangle, then it also contains the full rectangle. The convex hull of all rectangle corners is such a convex region, so it encloses all machines.

For any closed polygonal path that encloses all rectangle corners, the convex hull of that path also encloses the same points. The perimeter of the convex hull is not greater than the perimeter of the original enclosing polygon. Hence, a shortest valid enclosing path can be represented by the convex hull boundary.

Since the assignment also states that the optimal path is the convex hull boundary of all rectangle corners, computing that hull and summing its edge lengths gives the required minimum patrol length.

The bounding box of all rectangles is not sufficient in general. In diagonal arrangements of machines, the convex hull may contain diagonal edges, and its perimeter can be smaller than the perimeter of the bounding box.

## 4. Convex Hull Algorithm

Andrew's monotone chain algorithm is used to compute the convex hull.

The algorithm is suitable for this problem because:

- it handles large point sets efficiently
- it is based on sorting and orientation tests
- it has deterministic `O(M log M)` time complexity, where `M` is the number of points
- it is straightforward to implement with clear helper functions

Here:

```text
M = 4N
```

Therefore, the total complexity becomes:

```text
O(M log M) = O(N log N)
```

which satisfies the expected complexity requirement.

## 5. Sorting Requirement

The points are sorted by:

```text
x-coordinate first, then y-coordinate
```

This ordering is required by Andrew's monotone chain algorithm. After sorting, the lower hull can be built by scanning points from left to right, and the upper hull can be built by scanning points in the reverse direction.

Duplicate points are removed after sorting. Duplicates may occur when rectangles touch each other or share corner coordinates.

## 6. Cross Product And Orientation Test

The cross product is used to determine the orientation of three points.

For points `O`, `A`, and `B`:

```text
cross(O, A, B) = (A.x - O.x) * (B.y - O.y)
               - (A.y - O.y) * (B.x - O.x)
```

The result is interpreted as follows:

```text
cross > 0  => counter-clockwise turn
cross < 0  => clockwise turn
cross = 0  => collinear points
```

During hull construction, a point is removed when it creates a clockwise turn or becomes an unnecessary middle point on a straight boundary segment.

The removal condition is:

```text
while cross(second_last, last, current) <= 0:
    remove last
```

Using `<= 0` removes collinear middle points from the hull. This does not affect the perimeter, because the direct segment between the two extreme collinear points has the same length as the sum of the split segments through the middle point.

## 7. Distance Formula

After the convex hull has been computed, the length of each hull edge is calculated using Euclidean distance.

For two points:

```text
A = (x1, y1)
B = (x2, y2)
```

the distance is:

```text
distance(A, B) = sqrt((x2 - x1)^2 + (y2 - y1)^2)
```

## 8. Perimeter Formula

If the convex hull contains `k` points in boundary order:

```text
p0, p1, p2, ..., p(k-1)
```

then the perimeter is:

```text
perimeter = distance(p0, p1)
          + distance(p1, p2)
          + ...
          + distance(p(k-2), p(k-1))
          + distance(p(k-1), p0)
```

The final term is required because the patrol path is closed.

## 9. Algorithm Steps

The implementation follows these steps:

1. Read `N`.
2. For each rectangle, read `x1, y1, x2, y2`.
3. Normalize the rectangle coordinates.
4. Generate the four rectangle corners.
5. Store all generated corner points.
6. Sort all points by `x`, then by `y`.
7. Remove duplicate points.
8. Build the lower hull using the cross product orientation test.
9. Build the upper hull using the same orientation test.
10. Combine the hull parts into the final convex hull.
11. Sum the distances between consecutive hull points.
12. Output the perimeter with sufficient precision.

## 10. Complexity Analysis

Let:

```text
M = 4N
```

The operations have the following costs:

```text
Generating rectangle corners:  O(N)
Sorting generated points:      O(M log M)
Removing duplicate points:     O(M)
Building the convex hull:      O(M)
Computing the perimeter:       O(H)
```

where `H` is the number of points on the final hull.

The sorting step dominates the running time. Therefore:

```text
Total time complexity = O(M log M) = O(N log N)
```

The space usage is:

```text
O(M) = O(N)
```

because the generated corner points and hull points are stored.

## 11. Edge Cases Considered

The implementation is designed to handle:

- a single rectangle
- rectangles that touch by an edge or corner
- repeated corner points
- negative coordinates
- real-valued coordinates
- rectangle corners given in reverse order
- collinear points on the hull boundary
- diagonal machine arrangements where the convex hull is not the bounding box

## 12. Accuracy Considerations

The required output error is:

```text
10^-6
```

The implementation uses `long double` for coordinates, cross products, distance calculations, and perimeter accumulation. This provides sufficient numeric precision for the given coordinate range and output requirement.

The result is printed with 12 digits after the decimal point:

```cpp
cout << fixed << setprecision(12) << answer << '\n';
```

This output precision is greater than the required `10^-6` tolerance.

## 13. Conclusion

The rectangle patrol problem is reduced to a convex hull perimeter problem by using all rectangle corners as points. Andrew's monotone chain algorithm computes the convex hull in `O(N log N)` time, and the Euclidean distances along the hull boundary give the minimum required patrol path length.

This satisfies the mathematical correctness, time complexity, and precision requirements of the assignment.
