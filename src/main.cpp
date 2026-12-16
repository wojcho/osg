#include <osg/Geode>
#include <osg/Group>
#include <osg/ShapeDrawable>
#include <osgViewer/Viewer>

int main()
{
    osg::ref_ptr<osg::Group> root = new osg::Group;

    osg::ref_ptr<osg::Geode> geode = new osg::Geode;
    geode->addDrawable(
        new osg::ShapeDrawable(new osg::Box(osg::Vec3(0.0f, 0.0f, 0.0f), 1.0f)));

    root->addChild(geode);

    osgViewer::Viewer viewer;
    viewer.setSceneData(root);
    return viewer.run();
}
