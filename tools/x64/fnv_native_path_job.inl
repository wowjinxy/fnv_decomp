// PC 006e9bd0 .. 006eac70. Path replies own the solution, not the task.
// Ray queries live with the request and are only read by the frame after
// the worker has relinquished the job.
#include "fnv_native_paths.h"
#include "fnv_native_path_rays.h"
#include "PathingRequest.h"
#include <deque>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace {
struct PathQueryJob;
thread_local PathQueryJob* currentPath;

struct Ray {
    RayCastParam query;
    PathingSolutionExt reply;
};

struct PathQueryJob final : FnvPathJob {
    NiPointer<PathingRequest> request;
    NiPointer<ActorPathingMessageQueue> queue;
    NiPointer<PathingSolution> solution;
    std::deque<Ray> rays;
    bool requested = false;

    PathQueryJob(PathingRequest* path, ActorPathingMessageQueue* destination)
        : FnvPathJob(path), request(path), queue(destination) {}

    void Reply(bool ok) {
        queue->Push(ActorPathingMessage(ok ? PATHING_MESSAGE_TYPE_PMT_OK : PATHING_MESSAGE_TYPE_PMT_ERROR,
                                        solution));
    }
    void Cancel() override { Reply(false); }
    Result Search() override {
        AutoMemContext context(0x2d, true, "PathManager.cpp", 355);
        for (auto& ray : rays)
            if (!ray.reply.status) return AwaitRays;
        solution = new PathingSolution();
        requested = false;
        currentPath = this;
        bool ok = Pathing::BuildPath(request, solution);
        currentPath = nullptr;
        if (requested) return AwaitRays;
        Reply(ok);
        return Complete;
    }
    unsigned ComputeRays() override {
        unsigned total = 0;
        for (auto& ray : rays) {
            if (ray.reply.status) continue;
            PathingSearchRayCast search;
            ray.reply.status = search.BuildPath(&ray.query, &ray.reply);
            total += search.iRayCastCount;
            if (total > 10) break;
        }
        return total;
    }
};
}

unsigned FnvPaths::RayPath(PathingRequest* path, PathingLocation* start, PathingLocation* goal,
                           void* output, const BSSimpleArray<RayCastItem, 1024>* edges, bool atStart) {
    const unsigned type = edges ? !atStart : 2;
    if (currentPath) {
        if (path != currentPath->key) return 2;
        // 006ea510 / 006ea780: reuse a matching result within 0.1 game units.
        for (auto& ray : currentPath->rays) {
            if (ray.query.type != type || !ray.query.endLoc.IsCloseTo(goal, 0.1f) ||
                (start && !ray.query.startLoc.IsCloseTo(start, 0.1f))) continue;
            if (!ray.reply.status) currentPath->requested = true;
            if (ray.reply.status == 1) ray.reply.CopyTo(output);
            return ray.reply.status;
        }
        currentPath->rays.emplace_back();
    }
    Ray local;
    auto& ray = currentPath ? currentPath->rays.back() : local;
    ray.query.type = type;
    ray.query.pRequest = path;
    ray.query.endLoc = *goal;
    if (start) ray.query.startLoc = *start;
    if (edges && edges->iSize)
        ray.query.pathArray.assign(edges->pBuffer, edges->pBuffer + edges->iSize);
    if (currentPath) {
        currentPath->requested = true;
        return 0;
    }
    if (GetTaskletManager().IsTaskletThread(GetCurrentThreadId())) return 2;
    PathingSearchRayCast search;
    do {
        ray.reply.status = search.BuildPath(&ray.query, &ray.reply);
    } while (!ray.reply.status && edges);
    if (ray.reply.status == 1) ray.reply.CopyTo(output);
    return ray.reply.status;
}
