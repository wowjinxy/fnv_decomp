// 008846E0: ActorMover slot 8 is 009DDB70; PlayerMover overrides it
// with 009185E0. A missing mover is not the same as failed pathing.
#ifndef _WIN64
static_assert(offsetof(Actor, pActorMover) == 0x190);
#endif

unsigned int Actor::GetActorStateFlags() const
{
    return pActorMover ? pActorMover->GetMoveMode() : 0;
}

unsigned int Actor::GetActorStateFlags()
{
    return static_cast<const Actor*>(this)->GetActorStateFlags();
}
