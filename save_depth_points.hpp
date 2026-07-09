//
// Created by Takashi Michikawa on 2026/07/08.
//

#ifndef DEPTH2POINT_SAVE_DEPTH_POINTS_HPP
#define DEPTH2POINT_SAVE_DEPTH_POINTS_HPP
#include <format>
#include <array>
#include <vector>
#include <GLFW/glfw3.h>
#include <Eigen/Dense>
#include <mi/PlyComposer.hpp>
#include <mi/Projector.hpp>

void save_depth_points(const std::string& filename) {
        std::vector<Eigen::Vector3f> new_vertices;
        std::array<GLint,4> viewport;
        ::glGetIntegerv(GL_VIEWPORT, viewport.data());

        int width  = viewport[2];
        int height = viewport[3];

        std::vector<float> depth(static_cast<size_t>(width * height));
        ::glReadPixels(0, 0, width, height, GL_DEPTH_COMPONENT,GL_FLOAT,depth.data());

        Eigen::Matrix4d modelview, projection;
        ::glGetDoublev(GL_MODELVIEW_MATRIX, modelview.data());
        ::glGetDoublev(GL_PROJECTION_MATRIX, projection.data());

        mi::Projector prj (modelview, projection, viewport);
        for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                        double z = depth[ static_cast<size_t>(y * width + x)];
                        if (z >= 1.0f) continue;
                        Eigen::Vector3d p = prj.unproject(Eigen::Vector2d(x, y), z);
                        new_vertices.push_back(p.cast<float>());
                }
        }

        Eigen::MatrixXf v( new_vertices.size(),3);
        for (Eigen::Index i = 0; i < v.rows(); ++i){
                v.row(i) = new_vertices[static_cast<size_t>(i)];
        }

        mi::PlyComposer().vertex(v).write(filename);

}

#endif //DEPTH2POINT_SAVE_DEPTH_POINTS_HPP