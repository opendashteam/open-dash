#include "LineMesh.h"

#include "../utilities/MathUtils.h"
#include "../core/Graphics.h"

namespace opendash::engine
{

LineMesh::~LineMesh()
{
    if (internalMesh_) Graphics::get()->lineMeshDestroy(internalMesh_);
}

LineMesh::LineMesh(const std::vector<Point>& points, LineMode mode)
{
    points_ = points;
    mesh_ = computeOutlineMeshFromPoints(points, mode);
    mode_ = mode;
    internalMesh_ = Graphics::get()->lineMeshCreate(points, mode);
}

void LineMesh::draw() const
{
    if (internalMesh_) Graphics::get()->drawLineMesh(internalMesh_);
}

void LineMesh::setPoints(const std::vector<Point> &points)
{
    if (internalMesh_) Graphics::get()->lineMeshDestroy(internalMesh_);
    points_ = points;
    mesh_ = computeOutlineMeshFromPoints(points, mode_);
    internalMesh_ = Graphics::get()->lineMeshCreate(points, mode_);
}

}