#include <algorithm>
#include <utility>
#include "cinder/app/App.h"
#include "cinder/app/RendererGl.h"
#include "cinder/gl/gl.h"

using namespace ci;
using namespace ci::app;

const std::array<Color, 4> colors = {
    Color::hex(0xFF0000),
    Color::hex(0x00FF00),
    Color::hex(0x0000FF),
	Color::hex(0x000000),
};

const int colorsPerRow = 4;

struct LineInfo
{
	Color color;
};

struct PencilStep
{
	vec2 point;
	std::optional<LineInfo> newLineInfo;
};

class BonusApp : public App
{
public:
	BonusApp();
	void mouseDown(MouseEvent event) override;
	void mouseMove(MouseEvent event) override;
	void mouseDrag(MouseEvent event) override;
	void keyDown(KeyEvent event) override;
	void draw() override;

private:
	std::vector<PencilStep> mPoints;
	Color mSelectedColor;
	Rectf mPalletteBounds;
	std::array<Rectf, colors.size()> mColorButtons;

	void calculatePalletteDimensions();
	void drawPallette() const;
};

void prepareSettings(BonusApp::Settings* settings);