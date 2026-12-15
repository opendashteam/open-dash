#include "SDLGPUGraphics.h"
#include <glm/glm.hpp>
#include "../../../assets/shaders/common.h"

using namespace opendash::engine;

namespace opendash::platform
{

void SDLGPUGraphics::setViewProjectionMatrix(const glm::mat4& viewProjection) {
    assert(commandBuffer_ != nullptr);
    SDL_PushGPUVertexUniformData(commandBuffer_, UNIFORM_SLOT_VIEW_PROJECTION, &viewProjection, sizeof(viewProjection));
}

};