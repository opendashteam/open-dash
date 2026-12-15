#include "SpriteBatchTest.h"

namespace opendash
{

bool SpriteBatchTest::init() {
    batch_ = SpriteBatch::create();
    batch_->resize(16 * 16);

    auto spriteFrame = AssetManager::get()->getSpriteFrameByName("diffIcon_02_btn_001.png");
    if (!spriteFrame)
        return false;

    texture_ = spriteFrame->getTexture();
    Graphics::get()->setDrawColor({1, 1, 1, 0.8});

    for (int x = 0; x < 16; x++)
        for (int y = 0; y < 16; y++) {
            batch_->setSpriteFrame(y * 16 + x, spriteFrame, {x * 32, y * 32});
        }

    setContentSize(17 * 32, 17 * 32);
    setAnchorPoint(0.5f, 0.5f);

    return true;
}

void SpriteBatchTest::draw() {
    Graphics* gfx = Graphics::get();
    gfx->setTransform(getWorldTransform());
    gfx->setDrawColor({1, 0, 0, 1});
    batch_->draw(texture_);
}

};