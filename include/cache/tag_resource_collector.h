#ifndef CACHE_TAG_RESOURCE_COLLECTOR_H
#define CACHE_TAG_RESOURCE_COLLECTOR_H

struct s_tag_resource;

// Receives the map data a tag, a mesh or a cluster needs. Resources that belong together are collected as one molecule:
// find_or_add_resource_molecule gives its handle, predict_molecule tells whether it is dealt with already, and
// begin_prediction_molecule and end_prediction_molecule go around its resources and tags.
class c_tag_resource_collector
{
public:
    virtual long find_or_add_resource_molecule(long a, long b, long c) = 0;
    virtual bool predict_molecule(long prediction_molecule) = 0;
    virtual void begin_prediction_molecule(long prediction_molecule) = 0;
    virtual void end_prediction_molecule() = 0;
    virtual void add_resource(const s_tag_resource *resource) = 0;
    virtual void add_tag(long tag_index) = 0;
};

#endif // CACHE_TAG_RESOURCE_COLLECTOR_H
