# Voltway — EV Charging Station Placement and Trip Planning
Open this extracted folder in VS Code. In Terminal → New Terminal run **make gui** and open http://127.0.0.1:8765. Keep the terminal open. Ctrl+C stops the local server. For the menu run **make cli**. macOS and Linux require make and a C compiler. No npm, Java runtime, API key, or input file is needed.

## Demonstrate
1. The Delhi → Dehradun trip (150 km, 80%) covers 257 km in 332 simulated minutes. Each step shows remaining range. Recharging appears as a separate action.
2. Reduce range to 40 km. No outgoing Delhi road fits, even with a full battery.
3. Switch to Station sites. A ₹10 lakh budget selects Panipat and Saharanpur, for 137 estimated visits/day. Reduce it to ₹5 lakh to see the choice change.

## Design
engine.c contains the network and both algorithms. main.c connects the terminal menu and a loopback-only HTTP server to that engine. index.html displays results and draws the schematic. Change the city and road arrays to edit the demo network. The data is illustrative. Proposed installations are a separate investment scenario and do not change the routing network.

## Battery-aware routing objectives
Choose Fastest, Shortest or Lowest estimated energy in the form or CLI. All three run Dijkstra with an indexed binary min-heap over (city, remaining integer km). Driving consumes the road distance in range units. Full refills are available at modeled charger cities. Driving takes one minute per kilometre. Charging takes 10 minutes plus one minute per three range units restored, rounded up. The estimated energy is 180 Wh per kilometre driven plus an assumed 500 Wh of external overhead for each charging session. This simple model excludes terrain, weather, speed changes and traffic. Range is assessed separately from external charging overhead.

Fastest minimizes minutes, then distance. Shortest minimizes distance, then minutes. Eco minimizes estimated energy, then minutes and distance. All costs are additive and nonnegative, so extracting the best destination state yields the optimum for the chosen objective on the bundled graph. For S = cities × (range+1), E undirected roads and A feasible state transitions, runtime is O(S × E + A log S) with the current road-array scan. Working memory is O(S). The charging-stop DP separately selects full-refill stops on the geographic corridor and checks road legs where available. Online directions and station availability use different data from the simulated city network.

Try Indore → Muzaffarnagar with 400 km range and 50% battery. Compare the same input with ./ev trip 43 2 400 50 0 (fastest), 1 in the final position (shortest), and 2 (eco).

0/1 knapsack chooses each candidate installation at most once. The table compares skipping a site with buying it and using the remaining budget on earlier sites. This exhausts both possibilities for each item. Time and space are O(number of sites × budget). Estimates are additive. Candidate cost in lakh / visits per day: Haridwar 5/70, Panipat 6/85, Saharanpur 4/52, Muzaffarnagar expansion 7/88.

## Verify and export
Run make test. To save a result as JSON run ./ev trip 0 5 150 80 > trip.json or ./ev sites 10 > sites.json after building. City numbers appear in the CLI. This focused version implements two selected syllabus algorithms.

## India map
The browser map uses Leaflet and OpenStreetMap tiles. View India zooms out nationwide. Planner corridor returns to the 116 demo cities. The blue line connects the C itinerary's cities, with no street-level navigation. To look up actual station records, pan to a city, expand the Open Charge Map control, enter your personal API key and select Search this area. Green markers show open-data station records. Click a marker for the name, address and provider. The key is held in the page and sent to Open Charge Map only. Network access is required for the street map and lookup. The C algorithm still uses its bundled demo chargers.

Both city menus include 116 Indian cities. Start at 400 km full-charge range for long-distance demos. Added roads use approximate distances and simulated chargers.

## Journey charging
In Trip planner choose your endpoints, full range and starting charge. Charging along your journey updates automatically. Pick the connector used by your vehicle and expand the station cards for address, power, access, pricing when recorded, directions and source. Station listings are bundled with journey.js, so keep that file alongside index.html when running the project. See STATIONS.md for the data source and algorithm.

## Nationwide station locations
Keep national-stations.js in the project folder alongside journey.js. Select All connectors to see all recorded sites within 5 km of the selected route, including those without published connector details. Click a green pin for the station name, distance along the route and address; expand Other stations for directions. The labelled record date is independent of current availability.
