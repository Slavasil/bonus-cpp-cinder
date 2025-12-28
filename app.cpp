#include "app.h"
#include <print>

void prepareSettings(BonusApp::Settings* settings)
{
	settings->setMultiTouchEnabled(false);
}

BonusApp::BonusApp(): App(), mSelectedColor(Color::black())
{
    calculatePalletteDimensions();
}

void BonusApp::mouseDown(MouseEvent event)
{
    if (mPalletteBounds.contains(event.getPos())) {
        for (size_t i = 0; i < mColorButtons.size(); ++i) {
            if (mColorButtons[i].contains(event.getPos())) {
                std::println("changing color to index {}", i);
                mSelectedColor = colors[i];
                break;
            }
        }
        return;
    }
	mPoints.push_back({event.getPos(), {{mSelectedColor}}});
}

void BonusApp::mouseMove(MouseEvent event)
{
    std::println("mouse move: ({}, {})", event.getX(), event.getY());
}

void BonusApp::mouseDrag(MouseEvent event)
{
    std::println("mouse drag: ({}, {})", event.getX(), event.getY());
    mPoints.push_back({event.getPos(), {}});
}

void BonusApp::keyDown( KeyEvent event )
{
	if( event.getChar() == 'f' ) {
		setFullScreen(!isFullScreen());
	}
	else if( event.getCode() == KeyEvent::KEY_SPACE ) {
		mPoints.clear();
	}
	else if( event.getCode() == KeyEvent::KEY_ESCAPE ) {
		if( isFullScreen() )
			setFullScreen( false );
		else
			quit();
	}
}

void BonusApp::draw()
{
	gl::clear(Color::gray(1.0f));
    drawPallette();

    bool firstPoint = true;
	for (const auto& step : mPoints) {
        if(step.newLineInfo) {
            if (!firstPoint)
                gl::end();
            else
                firstPoint = false;
            gl::begin(GL_LINE_STRIP);
            gl::color(step.newLineInfo->color);
        }
        gl::vertex(step.point);
    }
	gl::end();
}

void BonusApp::calculatePalletteDimensions()
{
    const float palletteX = 15.0f;
    const float palletteY = 15.0f;
    const float buttonWidth = 50.0f;
    const float buttonHeight = 35.0f;
    const float padding = 4.0f;
    const float gap = 5.0f;
    const size_t columns = std::min(static_cast<size_t>(colorsPerRow), colors.size());
    const size_t rows = (colors.size() + colorsPerRow - 1) / colorsPerRow;
    float width = padding * 2.0f + columns * buttonWidth + (columns - 1) * gap;
    float height = padding * 2.0f + rows * buttonHeight + (rows - 1) * gap;
    mPalletteBounds = Rectf(palletteX, palletteY, palletteX + width, palletteY + height);
    float x = palletteX + padding;
    float y = palletteY + padding;
    for (size_t i = 0; i < colors.size(); ++i) {
        mColorButtons[i] = Rectf(x, y, x + buttonWidth, y + buttonHeight);
        x += buttonWidth + gap;
        if ((i + 1) % colorsPerRow == 0) {
            x = palletteX + padding;
            y += buttonHeight + gap;
        }
    }
}

void BonusApp::drawPallette() const
{
    gl::color(Color::gray(0.9f));
    gl::drawSolidRect(mPalletteBounds);
    for (size_t i = 0; i < colors.size(); ++i) {
        gl::color(colors[i]);
        gl::drawSolidRect(mColorButtons[i]);
    }
}
