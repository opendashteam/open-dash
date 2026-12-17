#pragma once

#include <vector>
#include "../core/types.h"

namespace opendash::engine
{

using InternalLineMesh = void*;

/*
    Represents a line with thickness.

    Results are based on the Open GL line segment
    rasterization algorithm (glLineWidth).
*/
class LineMesh {
public:
    LineMesh();
    explicit LineMesh(LineMode mode = LineMode::List) : mode_(mode) {}
    LineMesh(const std::vector<Point>& points, LineMode mode);
    ~LineMesh();

    LineMesh(const LineMesh&) = delete;
    LineMesh& operator=(const LineMesh&) = delete;

    
    void draw() const;

    /*
        Updates the mesh as well.
    */
    void setPoints(const std::vector<Point>& points);

    const std::vector<Point>& getPoints() const { return points_; }
    const OutlineMesh& getMesh() const { return mesh_; }
    LineMode getMode() const { return mode_; }

private:
    std::vector<Point> points_ = {};
    OutlineMesh mesh_;
    LineMode mode_ = LineMode::List;
    InternalLineMesh internalMesh_ = nullptr;
};

}