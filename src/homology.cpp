#include <bits/stdc++.h>

using namespace std;

// for hashmap, C++ doesnt support hashing for vector<int> by default
struct VectorHash
{
    size_t operator()(const vector<int> &v) const
    {
        size_t hash = 0;
        for (int x : v)
        {
            hash ^= hash * 31 + std::hash<int>()(x);
        }
        return hash;
    }
};

class Point
{
public:
    vector<double> coords;
    inline static double max_distance = 0.0;

    Point(const vector<double> &coords)
    {
        this->coords = coords;
    }

    static double calcDistance(const Point &p1, const Point &p2)
    {
        double distance = 0.0;

        for (int i = 0; i < p1.coords.size(); i++)
        {
            double diff = p2.coords[i] - p1.coords[i];
            distance += diff * diff;
        }

        return sqrt(distance);
    }

    static void setMaxDistance(double distance)
    {
        max_distance = distance;
    }

    static double getMaxDistance()
    {
        return max_distance;
    }
};

class Simplex
{
public:
    double birth_time;
    int dimension;
    vector<int> vertices;

    Simplex(double birth_time, int dimension, vector<int> vertices)
    {
        this->birth_time = birth_time;
        this->dimension = dimension;
        this->vertices = vertices;
    }
};

class Interval
{
public:
    int dimension;
    double birth;
    double death;
    int birth_simplex;
    int death_simplex;

    Interval(int dimension, double birth, double death, int birth_simplex, int death_simplex)
    {
        this->dimension = dimension;
        this->birth = birth;
        this->death = death;
        this->birth_simplex = birth_simplex;
        this->death_simplex = death_simplex;
    }
};

class vietorisRips
{
public:
    static vector<Simplex> filter(const vector<Point> &points, int maxDim)
    {
        int n = points.size();
        vector<Simplex> filtration;

        if (n == 0)
        {
            return filtration;
        }

        vector<vector<double>> distanceMatrix(n);

        for (int i = 0; i < n; i++)
        {

            distanceMatrix[i].resize(i);

            for (int j = 0; j < i; j++)
            {
                distanceMatrix[i][j] = Point::calcDistance(points[i], points[j]);
            }
        }

        double threshold = numeric_limits<double>::infinity();

        for (int i = 0; i < n; i++)
        {

            double maxDistance = 0.0;

            for (int j = 0; j < n; j++)
            {
                if (i == j)
                {
                    continue;
                }

                double distance = distanceMatrix[max(i, j)][min(i, j)];
                maxDistance = max(maxDistance, distance);
            }

            threshold = min(threshold, maxDistance);
        }

        cout << "Enclosing radius " << threshold << endl;

        // add 0-simplices(vertices)
        for (int i = 0; i < n; i++)
        {
            Simplex s = Simplex(0.0, 0, vector<int>{i});
            filtration.push_back(s);
        }

        // add 1-simplices(edges)
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                double distance_as_birthtime = distanceMatrix[j][i];

                if (distance_as_birthtime > threshold)
                {
                    continue;
                }
                Simplex s = Simplex(distance_as_birthtime, 1, vector<int>{i, j});
                filtration.push_back(s);
            }
        }

        // add 2-simplices(triangles)
        if (maxDim >= 1)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    double d1 = distanceMatrix[j][i];
                    // pruning
                    if (d1 > threshold)
                    {
                        continue;
                    }

                    for (int k = j + 1; k < n; k++)
                    {
                        double d2 = distanceMatrix[k][j];
                        double d3 = distanceMatrix[k][i];

                        double distance_as_birthtime = max({d1, d2, d3});

                        if (distance_as_birthtime > threshold)
                        {
                            continue;
                        }

                        Simplex s = Simplex(distance_as_birthtime, 2, vector<int>{i, j, k});
                        filtration.push_back(s);
                    }
                }
            }
        }

        // add 3-simplices(tetrahedrons)
        if (maxDim >= 2)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    // pruning
                    double d1 = distanceMatrix[j][i];

                    if (d1 > threshold)
                    {
                        continue;
                    }

                    for (int k = j + 1; k < n; k++)
                    {
                        double d2 = distanceMatrix[k][i];
                        double d4 = distanceMatrix[k][j];

                        if (max({d1, d2, d4}) > threshold)
                        {
                            continue;
                        }

                        for (int l = k + 1; l < n; l++)
                        {
                            double d3 = distanceMatrix[l][i];
                            double d5 = distanceMatrix[l][j];
                            double d6 = distanceMatrix[l][k];

                            double distance_as_birthtime = max({d1, d2, d3, d4, d5, d6});

                            if (distance_as_birthtime > threshold)
                            {
                                continue;
                            }

                            Simplex s = Simplex(distance_as_birthtime, 3, vector<int>{i, j, k, l});
                            filtration.push_back(s);
                        }
                    }
                }
            }
        }

        //  sort first by time then by dimension
        sort(filtration.begin(), filtration.end(), [](const Simplex &s1, const Simplex &s2)
             {
            if(s1.birth_time != s2.birth_time){
                return s1.birth_time<s2.birth_time;
            }
            if(s1.dimension!=s2.dimension){
                return s1.dimension<s2.dimension;
            }
            return s1.vertices<s2.vertices; });

        cout << "Filtration done, took " << filtration.size() << " simplices" << endl;

        return filtration;
    }
};

class BoundaryMatrix
{
public:
    // for now gonna use dense matrix ig
    // for future me sparse vector uwu
    static vector<vector<int>> getCombinations(const vector<int> &vertices)
    {
        vector<vector<int>> combinations;

        for (int i = 0; i < vertices.size(); i++)
        {
            vector<int> face;

            for (int j = 0; j < vertices.size(); j++)
            {
                if (j != i)
                {
                    face.push_back(vertices[j]);
                }
            }

            combinations.push_back(face);
        }

        return combinations;
    }

    static vector<vector<int>> getBoundaryMatrix(const vector<Simplex> &filtration)
    {

        int n = filtration.size();
        vector<vector<int>> boundaryMatrix(n);
        unordered_map<vector<int>, int, VectorHash> lookup;

        for (int i = 0; i < n; i++)
        {
            lookup.insert({filtration[i].vertices, i});
        }

        for (int i = 0; i < n; i++)
        {
            const vector<int> &temp = filtration[i].vertices;
            // 0-dimensional simplices no have boundary
            if (temp.size() <= 2)
            {
                continue;
            }
            vector<vector<int>> combinations = getCombinations(temp);
            for (int j = 0; j < combinations.size(); j++)
            {
                boundaryMatrix[i].push_back(lookup.at(combinations[j]));
            }
            sort(boundaryMatrix[i].begin(), boundaryMatrix[i].end());
        }
        return boundaryMatrix;
    }
};

class DisjointSet
{
private:
    vector<int> parent;
    vector<int> rank;
    vector<int> oldest;

public:
    DisjointSet(int n)
    {
        parent.resize(n);
        rank.resize(n, 0);
        oldest.resize(n);

        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
            oldest[i] = i;
        }
    }

    int find(int x)
    {
        if (parent[x] != x)
        {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    int unite(int x, int y)
    {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
        {
            return -1;
        }

        int birth = max(oldest[rootX], oldest[rootY]);
        int survivor = min(oldest[rootX], oldest[rootY]);

        if (rank[rootX] < rank[rootY])
        {
            swap(rootX, rootY);
        }

        parent[rootY] = rootX;
        oldest[rootX] = survivor;

        if (rank[rootX] == rank[rootY])
        {
            rank[rootX]++;
        }

        return birth;
    }
};

class Persistence
{

public:
    static vector<Interval> reduction(vector<vector<int>> &B, const vector<Simplex> &filtration, int maxDim)
    {
        int n = B.size();
        vector<int> killed(n, 0);
        vector<int> lowOfColumn(n, -1);
        unordered_map<int, int> lowestRowToColumn;

        int numberOfVertices = 0;

        for (int i = 0; i < n; i++)
        {
            if (filtration[i].dimension == 0)
            {
                numberOfVertices++;
            }
        }

        DisjointSet dsu(numberOfVertices);

        for (int i = 0; i < n; i++)
        {
            if (filtration[i].dimension == 0)
            {
                continue;
            }

            if (filtration[i].dimension == 1)
            {
                int birth = dsu.unite(filtration[i].vertices[0], filtration[i].vertices[1]);
                lowOfColumn[i] = birth;

                if (birth != -1)
                {
                    killed[birth] = 1;
                }

                continue;
            }

            int temp_low = getLow(B, i);

            while (temp_low != -1 && lowestRowToColumn.count(temp_low) != 0)
            {
                xorColumn(B, lowestRowToColumn[temp_low], i);
                temp_low = getLow(B, i);
            }
            lowOfColumn[i] = temp_low;
            if (temp_low != -1)
            {
                lowestRowToColumn[temp_low] = i;
                killed[temp_low] = 1;
            }
        }
        vector<Interval> intervals;

        // finite intervals
        for (int death = 0; death < lowOfColumn.size(); death++)
        {
            int birth = lowOfColumn[death];
            if (birth != -1)
            {
                int dimension = filtration[birth].dimension;
                double birth_time = filtration[birth].birth_time;
                double death_time = filtration[death].birth_time;

                Interval interval = Interval(
                    dimension,
                    filtration[birth].birth_time,
                    filtration[death].birth_time,
                    birth,
                    death);
                intervals.push_back(interval);
            }
        }

        // infinite intervals
        for (int birth = 0; birth < n; birth++)
        {
            if (lowOfColumn[birth] == -1 && killed[birth] == 0 && filtration[birth].dimension <= maxDim)
            {
                int dimension = filtration[birth].dimension;

                Interval interval = Interval(
                    dimension,
                    filtration[birth].birth_time,
                    -1,
                    birth,
                    -1);

                intervals.push_back(interval);
            }
        }

        return intervals;
    }

    static void printIntervals(const vector<Interval> &intervals)
    {
        ofstream file;
        file.open("all_intervals");

        for (int i = 0; i < intervals.size(); i++)
        {
            file << "H" << intervals[i].dimension << " : ";

            if (intervals[i].death == -1)
            {
                file << "(" << intervals[i].birth << ", " << "inf" << ")" << endl;
            }
            else
            {
                file << "(" << intervals[i].birth << ", " << intervals[i].death << ")" << endl;
            }
        }

        file.close();
    }

    static void printImportantIntervals(const vector<Interval> &intervals)
    {
        ofstream file;
        file.open("useful_intervals");

        double eps = 1e-6;

        for (int i = 0; i < intervals.size(); i++)
        {

            if (intervals[i].death != -1)
            {
                double length = intervals[i].death - intervals[i].birth;

                if (length <= eps)
                {
                    continue;
                }
            }

            file << "H" << intervals[i].dimension << " : ";

            if (intervals[i].death == -1)
            {
                file << "(" << intervals[i].birth << ", " << "inf" << ")" << endl;
            }
            else
            {
                file << "(" << intervals[i].birth << ", " << intervals[i].death << ")" << endl;
            }
        }

        file.close();
    }

    static void printBettiNumbers(const vector<Interval> &intervals, int maxDim)
    {
        ofstream file;
        file.open("betti_numbers");

        int maxDimension = maxDim;

        vector<int> totalIntervals(maxDimension + 1, 0);
        vector<int> killedIntervals(maxDimension + 1, 0);
        vector<int> bettiNumbers(maxDimension + 1, 0);

        for (int i = 0; i < intervals.size(); i++)
        {
            int dimension = intervals[i].dimension;

            totalIntervals[dimension]++;

            if (intervals[i].death == -1)
            {
                bettiNumbers[dimension]++;
            }
            else
            {
                killedIntervals[dimension]++;
            }
        }

        file << "interval counts" << endl;

        for (int i = 0; i <= maxDimension; i++)
        {
            file << "H" << i << " total intervals created : " << totalIntervals[i] << endl;
            file << "H" << i << " intervals killed : " << killedIntervals[i] << endl;
        }

        file << endl;
        file << "betti numbers" << endl;

        for (int i = 0; i <= maxDimension; i++)
        {
            file << "B" << i << " : " << bettiNumbers[i] << endl;
            cout << "B" << i << " : " << bettiNumbers[i] << endl;
        }

        file.close();
    }

private:
    static int getLow(const vector<vector<int>> &B, int col)
    {
        if (B[col].empty())
        {
            return -1;
        }
        return B[col].back();
    }

    static void xorColumn(vector<vector<int>> &B, int src, int dest)
    {
        // symmetric differences
        vector<int> temp;

        set_symmetric_difference(B[src].begin(), B[src].end(), B[dest].begin(), B[dest].end(), back_inserter(temp));

        B[dest].swap(temp);
    }
};

vector<Point> loadFromFile(string filename)
{
    vector<Point> points;

    ifstream file;
    file.open(filename);

    if (file.is_open() == false)
    {
        cout << "file could not be opened" << endl;
        return points;
    }

    string line;
    int dimension = 0;

    while (getline(file, line))
    {
        istringstream ss(line);
        vector<double> coords;
        double value;

        while (ss >> ws && !ss.eof())
        {
            if (!(ss >> value))
            {
                cout << "invalid coordinate" << endl;
                return {};
            }

            coords.push_back(value);
        }

        if (coords.empty())
        {
            continue;
        }

        if (dimension == 0)
        {
            dimension = coords.size();
        }

        if (coords.size() != dimension)
        {
            cout << "dimension mismatch" << endl;
            return {};
        }

        Point p(coords);
        points.push_back(p);
    }

    file.close();

    cout << "number of points loaded: " << points.size() << endl;

    return points;
}

int main()
{
    int maxDim = 1;

    vector<Point> points = loadFromFile("../point_generator/circle.txt");

    vector<Simplex> filtration = vietorisRips::filter(points, maxDim);

    vector<vector<int>> B = BoundaryMatrix::getBoundaryMatrix(filtration);

    vector<Interval> intervals = Persistence::reduction(B, filtration, maxDim);

    Persistence::printIntervals(intervals);
    Persistence::printImportantIntervals(intervals);
    Persistence::printBettiNumbers(intervals, maxDim);

    return 0;
}