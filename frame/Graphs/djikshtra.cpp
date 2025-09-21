#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

void djikshtra(vector<pair<ll,ll>> edges[], ll n){

    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;

    bool finalised[n] = {false};
    ll dist[n];
    for (int i = 0; i < n; i++)
        dist[i] = ((ll)INT_MAX) * 1000;

    pq.push({0, 0});
    
    while (!pq.empty())
    {
        auto temp = pq.top();
        pq.pop();
        ll node = temp.second;
        ll cur_dist = temp.first;

        if (finalised[node] == false)
        {
            finalised[node] = true;
            dist[node] = cur_dist;

            for (auto x : edges[node])
            {
                if (cur_dist + x.second < dist[x.first])
                {
                    // update and add to priority queue as well
                    dist[x.first] = cur_dist + x.second;
                    pq.push({dist[x.first], x.first});
                }
            }
        }
    }
    // for(int i = 0;i<n;i++)cout<<dist[i]<<" "; //uncomment to check distances
}

void djikstra(ll node,ll n,vector<pair<ll,ll>> edges[],ll dist[]){
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;

    bool finalised[n+1] = {false};
    for (int i = 0; i < n; i++)
        dist[i+1] = ((ll)INT_MAX) * 1000;

    pq.push({0, node});
    
    while (!pq.empty())
    {
        auto temp = pq.top();
        pq.pop();
        ll node = temp.second;
        ll cur_dist = temp.first;

        if (finalised[node] == false)
        {
            finalised[node] = true;
            dist[node] = cur_dist;

            for (auto x : edges[node])
            {
                if (cur_dist + x.second < dist[x.first])
                {
                    // update and add to priority queue as well
                    dist[x.first] = cur_dist + x.second;
                    pq.push({dist[x.first], x.first});
                }
            }
        }
    }
}