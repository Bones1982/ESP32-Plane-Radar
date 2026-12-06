#include "ui/feed_status.h"
#include <cassert>
int main(){using namespace ui;
 assert(feedStatus(0)==FeedStatus::Fresh);assert(feedStatus(29999)==FeedStatus::Fresh);
 assert(feedStatus(30000)==FeedStatus::Delayed);assert(feedStatus(60000)==FeedStatus::Delayed);
 assert(feedStatus(60001)==FeedStatus::Stale);assert(feedStatus(120000)==FeedStatus::Stale);
 assert(feedStatus(0)==FeedStatus::Fresh);
}