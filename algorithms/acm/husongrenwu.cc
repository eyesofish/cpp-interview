#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    if (!(cin >> n) || n <= 0)
    {
        return 0;
    }

    vector<long long> p(n), q(n), ans(n, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> p[i] >> q[i];
    }

    deque<int> team;
    vector<char> entered(n, 0), done(n, 0), active(n, 0);
    set<pair<long long, int>> unentered_by_p;
    set<pair<long long, int>> active_by_q;

    for (int i = 0; i < n; i++)
    {
        unentered_by_p.insert({p[i], i});
    }

    auto add_player = [&](int id, bool as_holder)
    {
        if (entered[id])
        {
            return;
        }
        entered[id] = 1;
        unentered_by_p.erase({p[id], id});
        team.push_back(id);
        if (!as_holder)
        {
            active[id] = 1;
            active_by_q.insert({q[id], id});
        }
    };

    auto remove_active = [&](int id)
    {
        if (!active[id])
        {
            return;
        }
        auto it = active_by_q.find({q[id], id});
        if (it != active_by_q.end())
        {
            active_by_q.erase(it);
        }
        active[id] = 0;
    };

    long long umbrella_pos = p[0];
    int holder = 0;
    int completed = 0;
    add_player(0, true);

    int next_never_entered = 0;
    while (next_never_entered < n && entered[next_never_entered])
    {
        next_never_entered++;
    }

    auto process_events_at = [&](long long pos)
    {
        // Rule: join events at the same position must be handled first.
        auto itp = unentered_by_p.lower_bound({pos, numeric_limits<int>::min()});
        while (itp != unentered_by_p.end() && itp->first == pos)
        {
            int id = itp->second;
            itp = unentered_by_p.erase(itp);
            entered[id] = 1;
            team.push_back(id);
            active[id] = 1;
            active_by_q.insert({q[id], id});
        }

        auto itq = active_by_q.lower_bound({pos, numeric_limits<int>::min()});
        while (itq != active_by_q.end() && itq->first == pos)
        {
            int id = itq->second;
            itq = active_by_q.erase(itq);
            active[id] = 0;
            if (!done[id])
            {
                done[id] = 1;
                completed++;
            }
        }
    };

    auto process_movement = [&](long long from, long long to)
    {
        if (from <= to)
        {
            long long cursor = from;
            const long long INF = numeric_limits<long long>::max();
            while (true)
            {
                long long next_p = INF;
                auto itp = unentered_by_p.lower_bound({cursor, numeric_limits<int>::min()});
                if (itp != unentered_by_p.end() && itp->first <= to)
                {
                    next_p = itp->first;
                }

                long long next_q = INF;
                auto itq = active_by_q.lower_bound({cursor, numeric_limits<int>::min()});
                if (itq != active_by_q.end() && itq->first <= to)
                {
                    next_q = itq->first;
                }

                long long nxt = min(next_p, next_q);
                if (nxt == INF)
                {
                    break;
                }

                process_events_at(nxt);
                if (nxt == to)
                {
                    break;
                }
                cursor = nxt + 1;
            }
            return;
        }

        long long cursor = from;
        const long long NEG_INF = numeric_limits<long long>::min();
        while (true)
        {
            long long next_p = NEG_INF;
            auto itp = unentered_by_p.upper_bound({cursor, numeric_limits<int>::max()});
            if (itp != unentered_by_p.begin())
            {
                --itp;
                if (itp->first >= to)
                {
                    next_p = itp->first;
                }
            }

            long long next_q = NEG_INF;
            auto itq = active_by_q.upper_bound({cursor, numeric_limits<int>::max()});
            if (itq != active_by_q.begin())
            {
                --itq;
                if (itq->first >= to)
                {
                    next_q = itq->first;
                }
            }

            long long nxt = max(next_p, next_q);
            if (nxt == NEG_INF)
            {
                break;
            }

            process_events_at(nxt);
            if (nxt == to)
            {
                break;
            }
            cursor = nxt - 1;
        }
    };

    while (completed < n)
    {
        if (holder == -1)
        {
            while (!team.empty() && done[team.front()])
            {
                team.pop_front();
            }

            if (!team.empty())
            {
                holder = team.front();
                remove_active(holder);
            }
            else
            {
                while (next_never_entered < n && entered[next_never_entered])
                {
                    next_never_entered++;
                }
                if (next_never_entered >= n)
                {
                    break;
                }

                int pick = next_never_entered;
                add_player(pick, true); // Pickup running time does not move the umbrella.
                holder = pick;
            }
        }

        long long target = q[holder];
        ans[holder] += llabs(target - umbrella_pos);
        process_movement(umbrella_pos, target);
        umbrella_pos = target;

        if (!done[holder])
        {
            done[holder] = 1;
            completed++;
        }

        if (!team.empty() && team.front() == holder)
        {
            team.pop_front();
        }
        else
        {
            auto it = find(team.begin(), team.end(), holder);
            if (it != team.end())
            {
                team.erase(it);
            }
        }
        holder = -1;
    }

    for (int i = 0; i < n; i++)
    {
        if (i)
        {
            cout << ' ';
        }
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}
