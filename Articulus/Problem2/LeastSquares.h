#pragma once
#include "Grid.h"

namespace Fit {
    // Accumulate normal equations one observation at a time. Systems have
    // at most five unknowns, so we never need an n by n matrix.
    template<int N>
    struct System {
        double rows[N][N+1];
        System() : rows() {}
        void add(const double (&v)[N], double target) {
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) rows[i][j] += v[i]*v[j];
                rows[i][N] += v[i]*target;
            }
        }

        bool solve(double (&answer)[N], double damping = 0) {
            double scale = 0;
            for (int i = 0; i < N; ++i) {
                rows[i][i] += damping * (1 + rows[i][i]);
                scale = std::max(scale, rows[i][i]);
            }
            for (int k = 0; k < N; ++k) {
                int pivot = k;
                for (int i = k+1; i < N; ++i)
                    if (std::abs(rows[i][k]) > std::abs(rows[pivot][k])) pivot = i;
                if (std::abs(rows[pivot][k]) <= 1e-12*scale) return false;
                if (pivot != k)
                    for (int j = k; j <= N; ++j) std::swap(rows[k][j], rows[pivot][j]);
                for (int i = k+1; i < N; ++i) {
                    double multiplier = rows[i][k] / rows[k][k];
                    for (int j = k; j <= N; ++j) rows[i][j] -= multiplier*rows[k][j];
                }
            }
            for (int i = N-1; i >= 0; --i) {
                double b = rows[i][N];
                for (int j = i+1; j < N; ++j) b -= rows[i][j]*answer[j];
                answer[i] = b / rows[i][i];
            }
            return true;
        }
    };

    inline Point centroid(const std::vector<Point>& points) {
        Point sum;
        for (Point p : points) { sum.x += p.x; sum.y += p.y; }
        return Point(sum.x/points.size(), sum.y/points.size());
    }

    // The model returns a signed distance and its derivatives. A rejected
    // step increases damping so the next trial stays closer to the estimate.
    template<int N, typename Model>
    double evaluate(const std::vector<Point>& points, const Model& model,
                    System<N>* equations) {
        double total = 0;
        for (Point p : points) {
            double gradient[N];
            double error = model.residual(p, gradient);
            total += error*error;
            if (equations) equations->add(gradient, -error);
        }
        return total;
    }

    template<int N, typename Model>
    void refine(const std::vector<Point>& points, Model& model) {
        double damping = 0.001;
        for (int trial = 0; trial < 60; ++trial) {
            System<N> equations;
            double error = evaluate(points, model, &equations);
            double step[N];
            if (error < 1e-20 || !equations.solve(step, damping)) break;
            Model candidate = model;
            if (candidate.move(step)) {
                double next = evaluate<N>(points, candidate, nullptr);
                if (next < error) {
                    model = candidate;
                    if (error - next < 1e-12*(1 + error)) break;
                    damping = std::max(1e-12, damping / 3);
                    continue;
                }
            }
            damping *= 10;
            if (damping > 1e10) break;
        }
    }
}
