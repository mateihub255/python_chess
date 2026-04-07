use('musiclab');

db.artists.drop();
db.festivals.drop();
db.performances.drop();

db.artists.insertMany([
{ name: "Luna", country: "RO", genres: ["pop", "electronic"] },
{ name: "Noir", country: "FR", genres: ["jazz"] },
{ name: "KraftWave", country: "DE", genres: ["electronic"] }
]);

db.festivals.insertMany([
{ name: "Retrograde", city: "Nibiru", year: 2025 },
{ name: "Night Jazz", city: "Paris", year: 2025 }
]);

const luna = db.artists.findOne({ name: "Luna" })._id;
const noir = db.artists.findOne({ name: "Noir" })._id;
const kw = db.artists.findOne({ name: "KraftWave" })._id;

const sp = db.festivals.findOne({ name: "Retrograde", year: 2025 })._id;
const nj = db.festivals.findOne({ name: "Night Jazz", year: 2025 })._id;

db.performances.insertMany([
{ artist_id: luna, festival_id: sp, date: ISODate("2025-07-12"), fee_eur: 1200,
mode: "non_pulsed" },
{ artist_id: kw, festival_id: sp, date: ISODate("2025-07-12"), fee_eur: 2000,
mode: "pulsed" },
{ artist_id: noir, festival_id: nj, date: ISODate("2025-10-03"), fee_eur: 1500,
mode: "non_pulsed" }
]);


db.performances.find({ fee_eur: 1200 });
//SELECT * FROM performances WHERE fee_eur = 1200;

db.festivals.find({ name: "Retrograde" });
//SELECT * FROM festivals WHERE name = "Retrograde";

db.artists.find({ country: "FR" }); 
//SELECT * FROM artists WHERE country = "FR";

db.artists.find({}, {name: 1, genres: 1});
//SELECT name, genres FROM artists;

db.artists.find({ country: "DE" }, {_id: 0, name: 1});
//SELECT name FROM artists WHERE country: "DE";

db.performances.find({ date: ISODate("2025-07-12") }, {_id: 0, artist_id: 1});
//SELECT artist_id FROM performances WHERE date = '2025-07-12';



db.performances.find().sort({ fee_eur: -1 }).limit(2);
// SELECT * FROM performances ORDER BY fee_eur DESC LIMIT 2;

db.festivals.find().sort({ city: 1 }).limit(1);
// SELECT * FROM festivals ORDER BY city ASC LIMIT 1;



db.artists.updateOne({ name: "Luna" }, { $addToSet: { genres: "indie" } });

db.festivals.updateOne({ name: "Retrograde" }, { $set: { city: "Mars City" } });

db.performances.updateMany({ fee_eur: { $lt: 1300 } }, { $inc: { fee_eur: 100 } });

db.artists.deleteOne({ name: "Noir" }); 

db.performances.deleteMany({ fee_eur: { $lt: 1500 } }); 



db.performances.find({ fee_eur: { $gt: 1000 } }).explain("executionStats");

db.artists.createIndex({ name: 1 }, { unique: true });
db.performances.createIndex({ fee_eur: -1 }); 

db.performances.find({ fee_eur: { $gt: 1000 } }).explain("executionStats"); 



db.performances.
    aggregate([{ $group: { _id: "$festival_id", count: { $sum: 1 }, total: { $sum: "$fee_eur" } } }]); 
// SELECT festival_id, COUNT(*), SUM(fee_eur) FROM performances GROUP BY festival_id;

db.performances.
    aggregate([
    { $sort: { fee_eur: -1 } },
    { $limit: 1 },
    { $project: { _id: 0, fee_eur: 1 } }
    ]); 
// SELECT fee_eur FROM performances ORDER BY fee_eur DESC LIMIT 1;



db.festivals.aggregate([
    {
    $lookup: {
    from: "performances",
    localField: "_id",
    foreignField: "festival_id",
    as: "shows"
    }
    },
    {
    $lookup: {
    from: "artists",
    localField: "shows.artist_id",
    foreignField: "_id",
    as: "artists_info"
    }
    }
    ]); 



db.festivals_embedded.drop();
db.festivals_embedded.insertMany([
    {
    name: "Retrograde",
    city: "Nibiru",
    year: 2025,
    performances: [
    { artist: { name: "Luna", country: "RO" }, fee_eur: 1200 },
    { artist: { name: "KraftWave", country: "DE" }, fee_eur: 2000 }
    ]
    }
    ]);



const artistIds = db.artists.find().toArray().map(d => d._id); 
const festivalIds = db.festivals.find().toArray().map(d => d._id);
let bulk = [];
for (let i = 0; i < 50000; i++) {
    bulk.push({
    artist_id: artistIds[i % artistIds.length],
    festival_id: festivalIds[i % festivalIds.length],
    date: new Date(),
    fee_eur: 1000 + (i % 2000),
    mode: "pulsed"
});
}
db.performances.insertMany(bulk);

db.performances.dropIndex({ fee_eur: -1 });
db.performances.find().sort({ fee_eur: -1 }).limit(5).explain("executionStats");

db.performances.createIndex({ fee_eur: -1 }); 
db.performances.find().sort({ fee_eur: -1 }).limit(5).explain("executionStats"); 