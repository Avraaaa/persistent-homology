# Journal

## 7th June, 2026

1. Currently I have implemented it using a naive implementation of boundary matrix.

2. For filtration, currently I am doing:

   ```txt
   maxPairwiseDistance = max over all i,j of dist(i,j)
   ```

   However in Ripser, if the user hasn't provided the cutoff distance then:

   ```txt
   enclosingRadius = min over i of max over j dist(i,j)
   ```

## 23rd June, 2026

1. Add 2 more print statements, one for only printing non zero length intervals, another for your betti numbers and the amount of simplices created for each d-dimension.

2. Add support for 3 simplices.

## 4th December, 2026

1. Made it work with points that have any number of coordinates.

2. Changed the boundary matrix to use sparse columns.

3. Added a distance matrix so I don't calculate the same distances again.

### Next goals

1. Have to understand the difference between max pairwise distance and enclosing radius, and how to use the latter.

2. Try the enclosing radius approach Ripser uses when no cutoff is given.



